#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root"
export PYTHONDONTWRITEBYTECODE=1
python3 tests/test_core.py
for name in tree23 minimum-degree-two30; do
  python3 src/check.py "data/$name.edges" "certificates/$name.json.gz"
done
bad="$(mktemp)"
trap 'rm -f "$bad"' EXIT
python3 - "$bad" <<'PY'
import gzip,json,sys
with gzip.open('certificates/tree23.json.gz','rt') as f: o=json.load(f)
o['root_actions']['D'].pop()
with gzip.open(sys.argv[1],'wt') as f: json.dump(o,f)
PY
if msg="$(python3 src/check.py data/tree23.edges "$bad" 2>&1)"; then
  printf 'ERROR: missing D branch was accepted\n'; exit 1
fi
printf '%s\n' "$msg" | grep -F 'REJECT: missing or wrong legal D root branch'
printf 'quick verification passed\n'
