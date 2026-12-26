Subject: Erdős #453 — census of Pomerance-bad indices n ≤ 10^6: 14,450 bad, max least witness 6,605 (partial, finite)

PARTIAL (computational only): a finite census for Erdős #453.
Erdős–Straus asked whether for all large n some i < n has
p_n^2 < p_{n-i} p_{n+i}; Pomerance (1979) disproved this, and the
problem is listed as disproved with no prize. Nothing asymptotic is
claimed and Pomerance's theorem is not reproved.

Definitions: n ≥ 2 is bad if no 1 ≤ i < n satisfies
p_{n-i} p_{n+i} > p_n^2; otherwise the least such i is its least
witness.

Claim (exact, n = 2..10^6): there are 14,450 bad n ≤ 10^6
(checkpoints: 4, 28, 146, 695, 3,127, 14,450 at
N = 10, 100, 10^3, 10^4, 10^5, 10^6). The maximum least witness is
6,605, attained at n = 838,372 (p_n = 12,821,261), the last of 71
least-witness records; the mean least witness over non-bad n is
≈ 28.216. Full bad list, records and histogram are in the repository
(bad453.txt, records453.txt, hist453.txt).

Method: C census (sieve to 4·10^7; exact stopping bound
p_{n-i}·p_{2n-2} ≤ p_n^2, valid since p_{n-i'} ≤ p_{n-i} and
p_{n+i'} ≤ p_{2n-2} for i' ≥ i, i' < n; exact 64-bit arithmetic).
A second C implementation (verify2.c) recomputes everything by
direct scan over all i < n with no stopping bound; a stdlib-only
Python verifier brute-forces n ≤ 5,000, checks consistency and
rejects three mutated data sets (negative controls).

Novelty checks, 2026-12-26: Erdős Problem a Day #453 (disproved, no
submitted attempt); Zenodo/DataCite (a 2026-12-13 claim of density
zero for bad n, not used here); OEIS (no sequence for this census
located). Dated searches, not a priority proof.

Repository: see README.md in this package for the GitHub URL once
published. Rerun: ./run.sh, or python3 verify.py (ALL CHECKS PASS).

Publish consent: yes.

David Balsa <davidbp87@gmail.com>

AI disclosure: this work was produced by Muse (Meta) Spark 1.3.
David Balsa authorised the work and did not personally check the
mathematics. Not peer reviewed.
