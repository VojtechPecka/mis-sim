#!/usr/bin/env python3
"""Lokální server simulátoru (Mac/Linux/Windows s Pythonem). Spuštění: python3 serve.py
Servíruje index.html a wasm/ a překládá C projekty (potřebuje clang s wasm-ld)."""
import glob, base64, json, os, re, shutil, subprocess, sys, tempfile
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
ROOT = os.path.dirname(os.path.abspath(__file__))
PORT = int(os.environ.get("PORT", "8000"))
SKIP_MAIN = {"platformMainMK.c", "3uloha_cviceni.c"}

def find_clang():
    for n in ("clang", "clang-19", "clang-18", "clang-17", "clang-16", "clang-15"):
        p = shutil.which(n)
        if p: return p
    for p in (r"C:\Program Files\LLVM\bin\clang.exe", "/opt/homebrew/opt/llvm/bin/clang", "/usr/local/opt/llvm/bin/clang"):
        if os.path.exists(p): return p
    return None

def has_wasm_ld(clang):
    d = os.path.dirname(clang)
    return bool(shutil.which("wasm-ld") or any(os.path.exists(os.path.join(d, n)) for n in ("wasm-ld", "wasm-ld.exe")))

def status():
    c = find_clang()
    if not c:
        return {"ok": False, "why": "Nenašel jsem překladač clang.", "hint": "Nainstaluj zdarma LLVM: ve Windows příkaz  winget install LLVM.LLVM  (pak zavři a znovu otevři start.bat), na Macu  brew install llvm  (a lld)."}
    if not has_wasm_ld(c):
        return {"ok": False, "why": "Clang je, ale chybí wasm-ld (součást balíčku lld).", "hint": "Na Macu: brew install lld, na Linuxu: apt install lld."}
    v = subprocess.run([c, "--version"], capture_output=True, text=True).stdout.splitlines()
    return {"ok": True, "compiler": (v[0] if v else "clang")}

def compile_project(req):
    c = find_clang()
    tmp = tempfile.mkdtemp(prefix="mis-sim-")
    try:
        srcs, incs = [], set()
        for f in req.get("files", []):
            rel = str(f.get("path", "")).replace("\\", "/")
            if not rel or rel.startswith("/") or re.match(r"^[A-Za-z]:", rel) or ".." in rel.split("/"):
                continue
            dst = os.path.join(tmp, *rel.split("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            text = str(f.get("text", ""))
            with open(dst, "w", encoding="utf-8", newline="") as fh: fh.write(text)
            d = os.path.dirname(dst)
            while len(d) >= len(tmp):
                incs.add(d); d = os.path.dirname(d)
            if rel.lower().endswith(".c") and os.path.basename(rel) not in SKIP_MAIN and not re.search(r"\bint\s+main\s*\(", text):
                srcs.append(dst)
        if not srcs:
            return {"ok": False, "log": "V projektu není žádný soubor .c, který by šel přeložit."}
        out = os.path.join(tmp, "out.wasm")
        cmd = [c, "--target=wasm32", "-O2", "-ffreestanding", "-fno-builtin", "-nostdlib", "-w", "-include", "stdbool.h", "-include", "stdint.h",
               "-I" + os.path.join(ROOT, "rt", "include")] + ["-I" + d for d in sorted(incs)] + \
              ["-Wl,--no-entry", "-Wl,--export-all", "-Wl,--allow-undefined", "-Wl,-z,stack-size=65536", "-Wl,--initial-memory=1048576",
               "-o", out] + sorted(glob.glob(os.path.join(ROOT, "rt", "*.c"))) + srcs
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=120)
        log = (r.stdout + r.stderr).replace(tmp + os.sep, "").replace(tmp, "")
        if r.returncode != 0 or not os.path.exists(out):
            return {"ok": False, "log": log or "Překlad selhal."}
        with open(out, "rb") as fh: data = fh.read()
        return {"ok": True, "log": log or "Překlad proběhl bez chyb (%d souborů .c)." % len(srcs), "wasm": base64.b64encode(data).decode()}
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

class H(SimpleHTTPRequestHandler):
    def __init__(self, *a, **k): super().__init__(*a, directory=ROOT, **k)
    def end_headers(self):
        self.send_header("Cache-Control", "no-cache"); super().end_headers()
    def host_ok(self):
        return (self.headers.get("Host", "").split(":")[0] in ("localhost", "127.0.0.1"))
    def send_json(self, obj, code=200):
        b = json.dumps(obj).encode("utf-8")
        self.send_response(code); self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(b))); self.end_headers(); self.wfile.write(b)
    def do_GET(self):
        if not self.host_ok(): return self.send_error(403)
        if self.path.split("?")[0] == "/api/status": return self.send_json(status())
        return super().do_GET()
    def do_POST(self):
        if not self.host_ok(): return self.send_error(403)
        if self.path != "/api/compile": return self.send_error(404)
        n = int(self.headers.get("Content-Length", "0"))
        if n > 16 * 1024 * 1024: return self.send_error(413)
        try: req = json.loads(self.rfile.read(n).decode("utf-8"))
        except Exception: return self.send_json({"ok": False, "log": "Neplatný požadavek."}, 400)
        if not status()["ok"]: return self.send_json({"ok": False, "log": status()["why"]})
        try: self.send_json(compile_project(req))
        except Exception as e: self.send_json({"ok": False, "log": "Chyba serveru: %s" % e})
    def log_message(self, *a): pass

if __name__ == "__main__":
    s = ThreadingHTTPServer(("127.0.0.1", PORT), H)
    print("Simulátor běží na http://localhost:%d/  (Ctrl+C = konec)" % PORT)
    try: s.serve_forever()
    except KeyboardInterrupt: pass
