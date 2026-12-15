#!/bin/sh
set -eu
here=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
export TMPDIR="$work"
cd "$here/proofs/W54"
sed '/^int main/,$d' threshold.cpp > "$work/threshold-core.hpp"
g++ -std=c++20 -O2 -w -I "$work" -I . warm-cert54.cpp -o "$work/warm-cert54"
"$work/warm-cert54" verify numbered-graph.tsv warm-policy.tsv
if [ "$#" -gt 0 ] && [ "$1" = --full ]; then
 "$work/warm-cert54" generate numbered-graph.tsv "$work/generated.tsv"
 cmp warm-policy.tsv "$work/generated.tsv"
 printf 'Fresh generation byte-identical\n'
fi
awk -F '\t' 'BEGIN{OFS=FS} !t&&NF>2{print $1,$2;t=1;next}{print}' warm-policy.tsv > "$work/missing-reply.tsv"
if "$work/warm-cert54" verify numbered-graph.tsv "$work/missing-reply.tsv" > "$work/neg" 2>&1; then exit 3; fi
grep -q 'no reply after dangerous D' "$work/neg"
printf 'Tamper test rejected missing reply\n'
