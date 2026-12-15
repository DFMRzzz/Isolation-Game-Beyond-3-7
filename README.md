# The Isolation Game Beyond the 3/7 Bound

**DFMRzzz · Research coordination · Preprint v1.0-rc3**

[English paper](paper/Q1955-full-en.pdf) · [中文版](README.zh-CN.md) · [Proof index](PROOF-INDEX.md)

DFMRzzz set the research goals and coordinated the project. AI agents contributed substantially to discovery, proofs, verification, code and writing. No external peer review has taken place. No redistribution licence is granted.

This is the long bilingual release candidate, separate from the frozen six-page short article. The nine-chapter PDFs are paper/Q1955-full-en.pdf and paper/Q1955-full-zh.pdf; the one-page reader's guide is paper/Q1955-guide-zh.pdf. The source entry points are paper/main-en.tex, paper/main-zh.tex, and paper/guide-zh.tex.

## Results and scope
- At every order at least 293: exponentially many nonisomorphic trees strictly violate the rounded 3/7 bound for either starter.
- The common extremal limit on trees is at least 47/108 (54-vertex certificate) and at most 4/9 − ε for an absolute, nonexplicit ε>0.
- Minimum degree at least two: 87/200 with connected witnesses and two hand proofs. 10/23 is historical.
- Subcubic trees: lower bound 26/61; 3/7 is a target lower bound, with gap 1/427. Exact 13q applies only to the stated port library. The 11.001 lower bound concerns the number of witnesses per parameter unit (61 added vertices), not game length.
- Exact general class constants and external peer review are not claimed.

PROOF-INDEX.md is the public crosswalk. The old short version is a separately frozen delivery; short-edition-SHA256SUMS.txt identifies its bytes. Private audit, account links and correspondence are not included. See [licence status](LICENCE-STATUS.md). This material was prepared with AI assistance and received internal review.

## Build and replay
Use XeLaTeX with amsmath, TikZ, fontspec, Latin Modern and Noto Serif CJK SC. For verification use Python 3.10+, Node 18+, GNU C++20 and Bash. No shell escape or online package downloads are required at build time.

    sha256sum -c SHA256SUMS
    bash paper/build.sh "$PWD/build"
    (cd paper && xelatex -no-shell-escape -halt-on-error -interaction=nonstopmode \
         -output-directory=../build -jobname=Q1955-guide-zh guide-zh.tex)
    bash reproduce.sh

Use bash reproduce.sh --full to regenerate the W54 policy and compare it byte for byte. See evidence/REPLAY-SCOPE.md. Historical tree-order enumerations are not part of the default run. The 108-point coverage checker confirms legal reply coverage and transports frozen representatives; it is not a new search of all 108-point positions. Earlier evidence-preparation notes are historical material, not the final release's scope.

If a minimal TeX Live installation has no xelatex.fmt yet, build its user format with fmtutil-user --byfmt xelatex (or use the format supplied by a full TeX Live installation).
