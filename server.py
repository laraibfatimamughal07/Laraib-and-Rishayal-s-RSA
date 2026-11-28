#!/usr/bin/env python3
"""RSA CRYPTO UI server. Run:  python server.py   then open http://localhost:8000
Serves index.html and forwards requests to your C++ code (rsa.cpp) via api.cpp."""
import json, os, subprocess, sys, shutil
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = os.path.join(HERE, "rsa_api.exe" if os.name == "nt" else "rsa_api")

def build():
    src = [os.path.join(HERE, "rsa.cpp"), os.path.join(HERE, "api.cpp")]
    if shutil.which("g++"):
        cmd = ["g++", "-std=c++17", "-O2", *src, "-o", EXE]
    elif shutil.which("cl"):
        cmd = ["cl", "/nologo", "/std:c++17", "/EHsc", "/O2", *src, "/Fe:" + EXE]
    else:
        sys.exit("No C++ compiler found (g++ or cl). Install one, or compile manually:\n"
                 "g++ -std=c++17 -O2 rsa.cpp api.cpp -o rsa_api")
    print("Compiling your RSA code...", " ".join(cmd))
    r = subprocess.run(cmd, cwd=HERE)
    if r.returncode: sys.exit("Compile failed.")

ARGS = {"keygen": ["p", "q", "e"], "encrypt": ["n", "e", "text"],
        "decrypt": ["n", "d", "blocks"], "break": ["n", "e", "cipher"]}

class H(BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def do_GET(self):
        path = os.path.join(HERE, "index.html")
        data = open(path, "rb").read()
        self.send_response(200); self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(data))); self.end_headers(); self.wfile.write(data)
    def do_POST(self):
        cmd = self.path.strip("/").split("/")[-1]
        try:
            body = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))) or b"{}")
            args = [str(body.get(k, "")) for k in ARGS[cmd]]
            out = subprocess.run([EXE, cmd, *args], capture_output=True, text=True, timeout=60).stdout
            json.loads(out)
        except Exception as ex:
            out = json.dumps({"ok": False, "error": "Server error: %s" % ex})
        data = out.encode()
        self.send_response(200); self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data))); self.end_headers(); self.wfile.write(data)

if __name__ == "__main__":
    build()
    print("Open http://localhost:8000")
    ThreadingHTTPServer(("127.0.0.1", 8000), H).serve_forever()
