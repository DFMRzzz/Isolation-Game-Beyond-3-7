#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root"
export PYTHONDONTWRITEBYTECODE=1
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
for name in tree23 minimum-degree-two30; do
 python3 src/solve.py "data/$name.edges" "$work/$name.json.gz"
 python3 src/check.py "data/$name.edges" "$work/$name.json.gz"
 cmp "certificates/$name.json.gz" "$work/$name.json.gz"
done
printf 'fresh finite certificate generation passed\n'
