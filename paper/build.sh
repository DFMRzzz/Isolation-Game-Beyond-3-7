#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
out=build
if [ $# -gt 0 ]; then out="$1"; fi
mkdir -p "$out"
out="$(realpath "$out")"
for lang in en zh; do
  for pass in 1 2 3; do
   xelatex -no-shell-escape -halt-on-error -interaction=nonstopmode \
     -output-directory="$out" -jobname="Q1955-full-$lang" "main-$lang.tex" \
     >"$out/$lang-pass$pass.stdout" 2>&1 || { tail -65 "$out/$lang-pass$pass.stdout" >&2; exit 1; }
  done
done
