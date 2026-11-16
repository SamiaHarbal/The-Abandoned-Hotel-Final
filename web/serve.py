"""Serve only the generated Web directory on localhost."""
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from functools import partial
from pathlib import Path

dist = Path(__file__).resolve().parent / 'dist'
required = ['index.html', 'index.js', 'index.wasm', 'index.data']
missing = [name for name in required if not (dist / name).is_file()]
if missing:
    raise SystemExit('Compilation necessaire. Fichiers absents : ' + ', '.join(missing))
SimpleHTTPRequestHandler.extensions_map['.wasm'] = 'application/wasm'
server = ThreadingHTTPServer(('127.0.0.1', 8000), partial(SimpleHTTPRequestHandler, directory=str(dist)))
print('Chrome : http://localhost:8000 — Ctrl+C pour arreter', flush=True)
try:
    server.serve_forever()
except KeyboardInterrupt:
    pass
finally:
    server.server_close()
