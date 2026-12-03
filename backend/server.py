from datetime import datetime, timezone
import json
import os
import platform
import subprocess
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs

from bson import ObjectId
from bson.errors import InvalidId
from pymongo import MongoClient, DESCENDING
from pymongo.errors import PyMongoError

BACKEND_PORT = int(os.environ.get("BACKEND_PORT", "8001"))
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
OUT_NAME = "bridge.exe" if platform.system() == "Windows" else "bridge.out"
OUT_FILE = os.path.join(BASE_DIR, OUT_NAME)
SRC_NAME = "bridge.c"

MONGO_URI = os.environ.get("MONGODB_URI", "mongodb://127.0.0.1:27017")
MONGO_DB_NAME = os.environ.get("MONGODB_DB", "uetxl_db")

_client = None
_db = None


def get_db():
    global _client, _db
    if _db is None:
        _client = MongoClient(MONGO_URI, serverSelectionTimeoutMS=3000)
        _client.admin.command("ping")
        _db = _client[MONGO_DB_NAME]
    return _db


def now_iso():
    return datetime.now(timezone.utc).isoformat()


def serialize_doc(doc):
    if doc is None:
        return None
    out = {}
    for k, v in doc.items():
        if k == "_id":
            out["id"] = str(v)
        elif isinstance(v, ObjectId):
            out[k] = str(v)
        else:
            out[k] = v
    return out


def compile_c():
    cmd = ["gcc", "-O2", SRC_NAME, "-o", OUT_NAME]
    try:
        res = subprocess.run(
            cmd,
            cwd=BASE_DIR,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
        return res.returncode == 0, res.stderr
    except FileNotFoundError:
        return False, "Không tìm thấy 'gcc'. Hãy cài MinGW / MSYS2 và thêm thư mục bin vào PATH."


def run_solver_binary(payload_dict):
    if not os.path.exists(OUT_FILE):
        ok, err = compile_c()
        if not ok:
            raise RuntimeError(f"Lỗi biên dịch C:\n{err}")

    body = json.dumps(payload_dict, ensure_ascii=False)
    proc = subprocess.run(
        [OUT_FILE],
        cwd=BASE_DIR,
        input=body,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=15,
    )
    if proc.returncode != 0:
        raise RuntimeError(f"Chương trình C thoát với mã {proc.returncode}:\n{proc.stderr}")

    data = json.loads(proc.stdout)
    data["logs"] = proc.stderr
    return data


class BackendAPIHandler(BaseHTTPRequestHandler):
    def _set_cors_headers(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")

    def do_OPTIONS(self):
        self.send_response(204)
        self._set_cors_headers()
        self.end_headers()

    def _read_json_body(self):
        content_len = int(self.headers.get("Content-Length", 0))
        if content_len <= 0:
            return {}
        raw = self.rfile.read(content_len).decode("utf-8", errors="replace")
        return json.loads(raw)

    def _send_json(self, obj, status=200):
        raw = json.dumps(obj, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self._set_cors_headers()
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)

    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path

        if path == "/api/health":
            try:
                get_db()
                self._send_json({"ok": True, "service": "uetxl-backend", "mongo": "connected", "db": MONGO_DB_NAME})
            except PyMongoError as e:
                self._send_json({"ok": False, "service": "uetxl-backend", "mongo": "disconnected", "error": str(e)}, status=503)
            return

        if path == "/api/datasets":
            try:
                docs = get_db().datasets.find().sort("updated_at", DESCENDING)
                self._send_json({"items": [serialize_doc(d) for d in docs]})
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return

        if path.startswith("/api/datasets/"):
            doc_id = path.split("/api/datasets/", 1)[1].strip("/")
            try:
                oid = ObjectId(doc_id)
                doc = get_db().datasets.find_one({"_id": oid})
                if not doc:
                    self._send_json({"error": "Không tìm thấy bộ dữ liệu"}, status=404)
                    return
                self._send_json(serialize_doc(doc))
            except InvalidId:
                self._send_json({"error": "ID không hợp lệ"}, status=400)
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return

        if path == "/api/timetables":
            qs = parse_qs(parsed.query)
            dataset_id = qs.get("dataset_id", [None])[0]
            query = {"dataset_id": dataset_id} if dataset_id else {}
            try:
                docs = get_db().timetables.find(query).sort("created_at", DESCENDING).limit(30)
                self._send_json({"items": [serialize_doc(d) for d in docs]})
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return

        self._send_json({"error": "Endpoint không tồn tại"}, status=404)

    def do_POST(self):
        parsed = urlparse(self.path)
        path = parsed.path

        if path == "/api/compile":
            ok, err = compile_c()
            self._send_json({"ok": ok, "error": err})
            return

        if path == "/api/datasets":
            try:
                body = self._read_json_body()
                doc = {
                    "name": (body.get("name") or "Bộ dữ liệu mới").strip(),
                    "description": (body.get("description") or "").strip(),
                    "config": body.get("config", {}),
                    "rooms": body.get("rooms", []),
                    "teachers": body.get("teachers", []),
                    "courses": body.get("courses", []),
                    "cohorts": body.get("cohorts", []),
                    "created_at": now_iso(),
                    "updated_at": now_iso(),
                }
                res = get_db().datasets.insert_one(doc)
                doc["_id"] = res.inserted_id
                self._send_json(serialize_doc(doc), status=201)
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            except Exception as e:
                self._send_json({"error": str(e)}, status=400)
            return

        if path == "/api/solve":
            try:
                body = self._read_json_body()
                solver_input = {
                    "room_num": len(body.get("rooms", [])),
                    "teacher_num": len(body.get("teachers", [])),
                    "course_num": len(body.get("courses", [])),
                    "cohort_num": len(body.get("cohorts", [])),
                    **(body.get("config") or {}),
                    "rooms": body.get("rooms", []),
                    "teachers": body.get("teachers", []),
                    "courses": body.get("courses", []),
                    "cohorts": body.get("cohorts", []),
                }
                result = run_solver_binary(solver_input)

                saved_id = None
                mongo_warning = None
                try:
                    tt_doc = {
                        "dataset_id": body.get("dataset_id"),
                        "dataset_name": body.get("dataset_name") or "Chưa lưu bộ dữ liệu",
                        "penalty": result.get("penalty", 0),
                        "entries": result.get("entries", []),
                        "logs": result.get("logs", ""),
                        "config": body.get("config", {}),
                        "created_at": now_iso(),
                    }
                    ins = get_db().timetables.insert_one(tt_doc)
                    saved_id = str(ins.inserted_id)
                except PyMongoError as me:
                    mongo_warning = f"Chưa lưu lịch sử vào MongoDB: {me}"

                result["timetable_id"] = saved_id
                if mongo_warning:
                    result["mongo_warning"] = mongo_warning
                self._send_json(result)
            except Exception as e:
                self._send_json({"error": str(e)}, status=500)
            return

        self._send_json({"error": "Endpoint không tồn tại"}, status=404)

    def do_PUT(self):
        parsed = urlparse(self.path)
        path = parsed.path
        if path.startswith("/api/datasets/"):
            doc_id = path.split("/api/datasets/", 1)[1].strip("/")
            try:
                oid = ObjectId(doc_id)
                body = self._read_json_body()
                update_fields = {"updated_at": now_iso()}
                for field in ("name", "description", "config", "rooms", "teachers", "courses", "cohorts"):
                    if field in body:
                        update_fields[field] = body[field]

                res = get_db().datasets.update_one({"_id": oid}, {"$set": update_fields})
                if res.matched_count == 0:
                    self._send_json({"error": "Không tìm thấy bộ dữ liệu"}, status=404)
                    return
                updated = get_db().datasets.find_one({"_id": oid})
                self._send_json(serialize_doc(updated))
            except InvalidId:
                self._send_json({"error": "ID không hợp lệ"}, status=400)
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return
        self._send_json({"error": "Endpoint không tồn tại"}, status=404)

    def do_DELETE(self):
        parsed = urlparse(self.path)
        path = parsed.path
        if path.startswith("/api/datasets/"):
            doc_id = path.split("/api/datasets/", 1)[1].strip("/")
            try:
                oid = ObjectId(doc_id)
                res = get_db().datasets.delete_one({"_id": oid})
                if res.deleted_count == 0:
                    self._send_json({"error": "Không tìm thấy bộ dữ liệu"}, status=404)
                    return
                self._send_json({"deleted": True, "id": doc_id})
            except InvalidId:
                self._send_json({"error": "ID không hợp lệ"}, status=400)
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return

        if path.startswith("/api/timetables/"):
            doc_id = path.split("/api/timetables/", 1)[1].strip("/")
            try:
                oid = ObjectId(doc_id)
                res = get_db().timetables.delete_one({"_id": oid})
                if res.deleted_count == 0:
                    self._send_json({"error": "Không tìm thấy bản ghi thời khóa biểu"}, status=404)
                    return
                self._send_json({"deleted": True, "id": doc_id})
            except InvalidId:
                self._send_json({"error": "ID không hợp lệ"}, status=400)
            except PyMongoError as e:
                self._send_json({"error": f"Lỗi MongoDB: {e}"}, status=500)
            return

        self._send_json({"error": "Endpoint không tồn tại"}, status=404)

    def log_message(self, format, *args):
        pass


if __name__ == "__main__":
    print("Đang biên dịch bridge.c + uetxl.h...")
    ok, err = compile_c()
    if ok:
        print(f"Biên dịch thành công -> {OUT_FILE}")
    else:
        print(f"Cảnh báo biên dịch:\n{err}")

    print(f"MongoDB URI: {MONGO_URI} | DB: {MONGO_DB_NAME}")
    print(f"Backend API đang chạy tại: http://127.0.0.1:{BACKEND_PORT}")
    try:
        HTTPServer(("127.0.0.1", BACKEND_PORT), BackendAPIHandler).serve_forever()
    except KeyboardInterrupt:
        print("\nĐã dừng backend.")