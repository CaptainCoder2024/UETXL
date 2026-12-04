import json
import os
import subprocess
import sys
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
BRIDGE_C = os.path.join(BASE_DIR, "bridge.c")
BRIDGE_EXE = os.path.join(BASE_DIR, "bridge.exe")
HISTORY_FILE = os.path.join(BASE_DIR, "timetable_history.json")
BACKEND_PORT = int(os.environ.get("BACKEND_PORT", "8001"))


def load_history():
    if not os.path.exists(HISTORY_FILE):
        return []
    try:
        with open(HISTORY_FILE, "r", encoding="utf-8") as f:
            data = json.load(f)
            return data if isinstance(data, list) else []
    except Exception:
        return []


def save_history(items):
    with open(HISTORY_FILE, "w", encoding="utf-8") as f:
        json.dump(items[:50], f, ensure_ascii=False, indent=2)


def compile_bridge():
    if not os.path.exists(BRIDGE_C):
        return False, f"Không tìm thấy {BRIDGE_C}"
    cmd = ["gcc", "-O2", "-std=c11", BRIDGE_C, "-o", BRIDGE_EXE]
    proc = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if proc.returncode != 0:
        err = (proc.stderr or "") + "\n" + (proc.stdout or "")
        return False, err.strip()
    return True, "OK"


def ensure_bridge():
    if not os.path.exists(BRIDGE_EXE):
        return compile_bridge()
    if os.path.getmtime(BRIDGE_C) > os.path.getmtime(BRIDGE_EXE):
        return compile_bridge()
    return True, "OK"


def build_solver_input(payload):
    cfg = payload.get("config") or {}
    rooms = payload.get("rooms") or []
    teachers = payload.get("teachers") or []
    courses = payload.get("courses") or []
    cohorts = payload.get("cohorts") or []

    important_periods = cfg.get("important_periods")
    if not isinstance(important_periods, list):
        important_periods = []

    return {
        "room_num": len(rooms),
        "teacher_num": len(teachers),
        "course_num": len(courses),
        "cohort_num": len(cohorts),
        "period_per_day": int(cfg.get("period_per_day", 4)),
        "day_num": int(cfg.get("day_num", 6)),
        "important_periods": important_periods,
        "penalty_teacher_on_same_period": int(
            cfg.get("penalty_teacher_on_same_period", cfg.get("teacher_same_period_penalty", 1000000000))
        ),
        "penalty_teacher_on_unavailable": int(
            cfg.get("penalty_teacher_on_unavailable", cfg.get("teacher_unavailable_penalty", 1000000000))
        ),
        "penalty_teacher_over_max_daily": int(cfg.get("penalty_teacher_over_max_daily", 1000000000)),
        "penalty_room_on_same_period": int(
            cfg.get("penalty_room_on_same_period", cfg.get("room_same_period_penalty", 1000000000))
        ),
        "penalty_room_on_unavailable": int(
            cfg.get("penalty_room_on_unavailable", cfg.get("room_unavailable_penalty", 1000000000))
        ),
        "penalty_room_over_capacity": int(cfg.get("penalty_room_over_capacity", 1000000000)),
        "penalty_course_at_wrong_room": int(
            cfg.get("penalty_course_at_wrong_room", cfg.get("course_wrong_room_penalty", 1000000000))
        ),
        "penalty_course_on_unavailable": int(cfg.get("penalty_course_on_unavailable", 1000000000)),
        "penalty_cohort_courses_on_same_period": int(
            cfg.get("penalty_cohort_courses_on_same_period", 1000000000)
        ),
        "penalty_important_course_out_important_period": int(
            cfg.get("penalty_important_course_out_important_period", 10)
        ),
        "penalty_normal_course_out_important_period": int(
            cfg.get("penalty_normal_course_out_important_period", 0)
        ),
        "penalty_elective_in_important_period": int(cfg.get("penalty_elective_in_important_period", 2)),
        "penalty_cohort_large_idle_gap_in_day": int(cfg.get("penalty_cohort_large_idle_gap_in_day", 5)),
        "penalty_cohort_large_continuous_period_in_day": int(
            cfg.get("penalty_cohort_large_continuous_period_in_day", 5)
        ),
        "penalty_teacher_large_idle_gap_in_day": int(cfg.get("penalty_teacher_large_idle_gap_in_day", 5)),
        "penalty_teacher_large_continuous_period_in_day": int(
            cfg.get("penalty_teacher_large_continuous_period_in_day", 5)
        ),
        "solver_max_iter_num": int(cfg.get("solver_max_iter_num", 1000)),
        "solver_tabu_tenure": int(cfg.get("solver_tabu_tenure", 36)),
        "solver_seed": int(cfg.get("solver_seed", 67)),
        "solver_large_gap_period_num": int(cfg.get("solver_large_gap_period_num", 2)),
        "solver_large_continuous_period_num": int(cfg.get("solver_large_continuous_period_num", 3)),
        "rooms": rooms,
        "teachers": teachers,
        "courses": courses,
        "cohorts": cohorts,
    }


def run_bridge_solver(payload):
    ok, msg = ensure_bridge()
    if not ok:
        return None, f"Lỗi biên dịch C:\n{msg}"

    solver_input = build_solver_input(payload)
    try:
        proc = subprocess.run(
            [BRIDGE_EXE],
            input=json.dumps(solver_input),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=60,
        )
    except subprocess.TimeoutExpired:
        return None, "Thuật toán xếp lịch chạy quá thời gian giới hạn (60s)."
    except Exception as e:
        return None, f"Không thể thực thi bộ xếp lịch: {e}"

    if proc.returncode != 0:
        err = (proc.stderr or "").strip() or (proc.stdout or "").strip() or "Lỗi không xác định khi chạy xếp lịch."
        return None, err

    raw_out = (proc.stdout or "").strip()
    start = raw_out.find("{")
    end = raw_out.rfind("}")
    if start == -1 or end == -1:
        return None, f"Kết quả đầu ra không hợp lệ:\n{raw_out}"

    try:
        parsed = json.loads(raw_out[start : end + 1])
    except Exception as e:
        return None, f"Lỗi đọc JSON kết quả: {e}\nOutput: {raw_out}"

    entries = parsed.get("entries") or []
    penalty = parsed.get("penalty", 0)
    return {"penalty": penalty, "entries": entries}, None


class APIHandler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, format, *args):
        return

    def _set_cors(self):
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")

    def _send_json(self, status_code, body_obj):
        raw = json.dumps(body_obj, ensure_ascii=False).encode("utf-8")
        self.send_response(status_code)
        self._set_cors()
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)

    def _read_json_body(self):
        length = int(self.headers.get("Content-Length", "0"))
        if length <= 0:
            return {}
        raw = self.rfile.read(length).decode("utf-8", errors="replace")
        return json.loads(raw)

    def do_OPTIONS(self):
        self.send_response(204)
        self._set_cors()
        self.send_header("Content-Length", "0")
        self.end_headers()

    def do_GET(self):
        path = self.path.split("?", 1)[0]
        if path == "/api/health":
            self._send_json(200, {"ok": True, "mode": "json-only"})
        elif path == "/api/history":
            self._send_json(200, {"items": load_history()})
        else:
            self._send_json(404, {"error": "Endpoint không tồn tại."})

    def do_POST(self):
        path = self.path.split("?", 1)[0]
        try:
            body = self._read_json_body()
        except Exception as e:
            self._send_json(400, {"error": f"Dữ liệu gửi lên không phải JSON hợp lệ: {e}"})
            return

        if path == "/api/compile":
            ok, msg = compile_bridge()
            if ok:
                self._send_json(200, {"ok": True})
            else:
                self._send_json(400, {"ok": False, "error": msg})
            return

        if path == "/api/solve":
            result, err = run_bridge_solver(body)
            if err:
                self._send_json(400, {"error": err})
                return

            record = {
                "id": datetime.now(timezone.utc).strftime("%Y%m%d%H%M%S%f"),
                "created_at": datetime.now(timezone.utc).isoformat(),
                "dataset_name": body.get("dataset_name") or "Dữ liệu JSON",
                "penalty": result["penalty"],
                "entries": result["entries"],
                "config": body.get("config") or {},
            }
            history = load_history()
            history.insert(0, record)
            save_history(history)

            self._send_json(200, {
                "id": record["id"],
                "penalty": result["penalty"],
                "entries": result["entries"],
            })
            return

        self._send_json(404, {"error": "Endpoint không tồn tại."})

    def do_DELETE(self):
        path = self.path.split("?", 1)[0]
        if path == "/api/history":
            save_history([])
            self._send_json(200, {"ok": True})
            return
        if path.startswith("/api/history/"):
            item_id = path.split("/api/history/", 1)[1]
            history = [h for h in load_history() if h.get("id") != item_id]
            save_history(history)
            self._send_json(200, {"ok": True})
            return
        self._send_json(404, {"error": "Endpoint không tồn tại."})


def main():
    ok, msg = ensure_bridge()
    if ok:
        print("Biên dịch bridge.exe thành công.")
    else:
        print(f"Cảnh báo biên dịch: {msg}", file=sys.stderr)

    server = ThreadingHTTPServer(("127.0.0.1", BACKEND_PORT), APIHandler)
    print(f"Chế độ: Chỉ dùng file JSON | Backend API chạy tại: http://127.0.0.1:{BACKEND_PORT}")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()