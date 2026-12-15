# Verify this interim evidence release
Requires Bash, GNU sha256sum, Python 3.10+, and for W54 G++ with C++20. From the archive root:

    sha256sum -c SHA256SUMS
    bash reproduce/quick.sh
    python3 src/verify_composition.py
    sh reproduce/replay54.sh

The optional argument --full to replay54.sh regenerates the W54 policy, not just checks it; only a run explicitly logged as regeneration counts. The small fixed certificates may be regenerated separately with bash reproduce/full-included.sh. None of these commands runs the historical enumeration by tree order or an expensive exploratory search. The separate log records what ran for this package. There is deliberately no build command for the unfinished bilingual long manuscript in this bundle.
