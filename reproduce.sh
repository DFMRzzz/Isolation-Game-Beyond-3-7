#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export PYTHONDONTWRITEBYTECODE=1
mode=
if [ $# -gt 0 ]; then mode="$1"; fi
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
(cd evidence; bash reproduce/quick.sh; python3 -B src/verify_composition.py)
if [ "$mode" = --full ]; then
  (cd evidence; bash reproduce/full-included.sh; bash reproduce/replay54.sh --full)
else
  (cd evidence; bash reproduce/replay54.sh)
fi
python3 -B evidence/src/check_additions.py
python3 -B evidence/src/check_active_rules.py
python3 -B evidence/src/branch_prices.py --boards
python3 -B evidence/proofs/subcubic-dependency/004B-04-tail-special-pairs.py
python3 -B proofs/price.py
python3 -B proofs/growth.py
node proofs/z30.js
if [ "$mode" = --full ]; then
  node proofs/z30-audit.js
  (cd evidence/certificates/J61; g++ -std=c++20 -O3 -w junction.cpp -o "$work/junction61";
   { "$work/junction61" 600000 1 0 <witness61.in; "$work/junction61" 800000 0 1 <witness61.in; } >"$work/j61.log";
   cmp witness61.independent.log "$work/j61.log"; cat "$work/j61.log")
fi
python3 -B evidence/src/h100_folded.py | awk '/^100 /{print $1,$2,$3,$5}' >"$work/h100.tsv"
printf '100 43.5 43.5 5066\n100 43.5 43.5 5519\n' >"$work/h100-expected.tsv"
cmp "$work/h100.tsv" "$work/h100-expected.tsv"
node evidence/proofs/hg-pair/pair18.js >"$work/pair18.json"
cmp evidence/proofs/hg-pair/pair18.json "$work/pair18.json"
cp -a evidence/certificates/open108 "$work/open108"
python3 -B "$work/open108/certify-A.py" >"$work/open108.log"
grep -q 'legal reply rows=212 ; representative proofs=64 ; named D replies=44' "$work/open108.log"
cat "$work/h100.tsv" "$work/pair18.json" "$work/open108.log"
