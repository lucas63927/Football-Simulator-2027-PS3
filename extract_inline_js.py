#!/usr/bin/env python3
"""Extrai scripts JavaScript inline de um arquivo HTML para análise.

Uso:
    python3 tools/extract_inline_js.py Football_Simulator_2027_v41.html
"""
from html.parser import HTMLParser
from pathlib import Path
import sys

class ScriptExtractor(HTMLParser):
    def __init__(self):
        super().__init__()
        self.in_script = False
        self.external = False
        self.parts = []
        self.scripts = []

    def handle_starttag(self, tag, attrs):
        if tag.lower() == "script":
            self.in_script = True
            self.external = any(k.lower() == "src" for k, _ in attrs)
            self.parts = []

    def handle_data(self, data):
        if self.in_script and not self.external:
            self.parts.append(data)

    def handle_endtag(self, tag):
        if tag.lower() == "script" and self.in_script:
            content = "".join(self.parts).strip()
            if content:
                self.scripts.append(content)
            self.in_script = False
            self.external = False
            self.parts = []

def main():
    if len(sys.argv) != 2:
        raise SystemExit("Informe o caminho do arquivo HTML.")
    source = Path(sys.argv[1])
    if not source.is_file():
        raise SystemExit(f"Arquivo não encontrado: {source}")
    parser = ScriptExtractor()
    parser.feed(source.read_text(encoding="utf-8", errors="replace"))
    out_dir = Path("extracted_js")
    out_dir.mkdir(exist_ok=True)
    for i, script in enumerate(parser.scripts, start=1):
        (out_dir / f"script_{i:02d}.js").write_text(script + "\n", encoding="utf-8")
    print(f"{len(parser.scripts)} script(s) inline extraído(s) em {out_dir}/")

if __name__ == "__main__":
    main()
