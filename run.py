#!/usr/bin/env python3
import os
import shutil
import subprocess
import sys
import time
import webbrowser
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parent
BACKEND_DIR = ROOT_DIR / "backend"
FRONTEND_DIR = ROOT_DIR / "frontend"
SERVER_PY = BACKEND_DIR / "server.py"
BRIDGE_C = BACKEND_DIR / "bridge.c"
BRIDGE_EXE = BACKEND_DIR / ("bridge.exe" if os.name == "nt" else "bridge")

BACKEND_PORT = int(os.environ.get("BACKEND_PORT", "8001"))
FRONTEND_PORT = int(os.environ.get("FRONTEND_PORT", "3000"))


def setup_env():
    gcc_dirs = [
        r"C:\msys64\ucrt64\bin",
        r"C:\msys64\mingw64\bin",
        r"C:\MinGW\bin",
    ]
    path_parts = [p for p in gcc_dirs if os.path.isdir(p)]
    current_path = os.environ.get("PATH", "")
    for p in path_parts:
        if p not in current_path:
            current_path = p + os.pathsep + current_path
    os.environ["PATH"] = current_path


def build_c_bridge_o3():
    gcc = shutil.which("gcc")
    if not gcc:
        print("Không tìm thấy gcc trong PATH, sẽ dùng mức biên dịch mặc định của server.py.", file=sys.stderr)
        return
    if not BRIDGE_C.exists():
        print(f"Không tìm thấy {BRIDGE_C}", file=sys.stderr)
        return

    include_flags = [f"-I{BACKEND_DIR}"]
    if (ROOT_DIR / "uetxl.h").exists():
        include_flags.append(f"-I{ROOT_DIR}")

    cmd = [gcc, "-O3", "-std=c11", *include_flags, str(BRIDGE_C), "-o", str(BRIDGE_EXE)]
    proc = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if proc.returncode != 0:
        print("Lỗi biên dịch C với -O3:\n" + ((proc.stderr or "") + (proc.stdout or "")).strip(), file=sys.stderr)
        sys.exit(proc.returncode)
    print(f"Đã biên dịch {BRIDGE_EXE.name} với -O3.")


def main():
    setup_env()
    build_c_bridge_o3()
    procs = []

    try:
        if SERVER_PY.exists():
            p_backend = subprocess.Popen(
                [sys.executable, str(SERVER_PY)],
                cwd=str(BACKEND_DIR),
                env=os.environ.copy(),
            )
            procs.append(p_backend)
        else:
            print(f"Không tìm thấy {SERVER_PY}", file=sys.stderr)

        if FRONTEND_DIR.exists():
            p_frontend = subprocess.Popen(
                [sys.executable, "-m", "http.server", str(FRONTEND_PORT), "--bind", "127.0.0.1"],
                cwd=str(FRONTEND_DIR),
                env=os.environ.copy(),
            )
            procs.append(p_frontend)
        else:
            print(f"Không tìm thấy {FRONTEND_DIR}", file=sys.stderr)

        time.sleep(0.8)
        webbrowser.open(f"http://localhost:{FRONTEND_PORT}")

        while True:
            for p in procs:
                if p.poll() is not None:
                    raise KeyboardInterrupt
            time.sleep(1)
    except KeyboardInterrupt:
        for p in procs:
            if p.poll() is None:
                p.terminate()
        for p in procs:
            try:
                p.wait(timeout=3)
            except Exception:
                p.kill()


if __name__ == "__main__":
    main()