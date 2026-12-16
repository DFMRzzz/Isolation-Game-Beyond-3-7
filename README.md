# The Isolation Game Beyond the 3/7 Bound

**DFMRzzz · Research coordination · Preprint v1.0-rc4**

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

## Related work (16 December 2026)

Brian Hearn, Pedram Noohi and Cameron Strachan give the same 23-vertex construction in [Proposition 2.2 of *Counterexamples to the 3/7-conjecture for the isolation game*](https://arxiv.org/html/2612.22705v1#S2). Their $T_{23}$ is the block $B(3)$ in [§2 of rc4](paper/chapters/en-02.tex). Their hub $c$ and leaf $b$ correspond to our root $r$ and port $\ell$. Both constructions add edges between the ports according to the skeleton graph. Taking the seven-vertex path as the skeleton gives the same 161-vertex tree and the same lower bound of 70 moves for either starting player.

The exact game lengths for the single 23-vertex block, the exponential count of nonisomorphic counterexamples for every $n \ge 293$, and the lower bound $47/108$ and upper bound $4/9 - \varepsilon$ for some $\varepsilon>0$ on the common extremal limit for trees are separate results in rc4. We make no claim about the order of discovery.

## Build and replay
Use XeLaTeX with amsmath, TikZ, fontspec, Latin Modern and Noto Serif CJK SC. For verification use Python 3.10+, Node 18+, GNU C++20 and Bash. No shell escape or online package downloads are required at build time.

    sha256sum -c SHA256SUMS
    bash paper/build.sh "$PWD/build"
    (cd paper && xelatex -no-shell-escape -halt-on-error -interaction=nonstopmode \
         -output-directory=../build -jobname=Q1955-guide-zh guide-zh.tex)
    bash reproduce.sh

Use bash reproduce.sh --full to regenerate the W54 policy and compare it byte for byte. See evidence/REPLAY-SCOPE.md. Historical tree-order enumerations are not part of the default run. The 108-point coverage checker confirms legal reply coverage and transports frozen representatives; it is not a new search of all 108-point positions. Earlier evidence-preparation notes are historical material, not the final release's scope.

If a minimal TeX Live installation has no xelatex.fmt yet, build its user format with fmtutil-user --byfmt xelatex (or use the format supplied by a full TeX Live installation).
