# Erdős #453 — census of Pomerance-bad indices n ≤ 10^6 (partial, finite)

**Status of the problem.** Erdős–Straus asked whether, for the n-th
prime p_n and all large n, there is some i < n with

    p_n^2 < p_{n-i} * p_{n+i}.

Pomerance (1979) disproved this: there are infinitely many n with
p_{n-i} * p_{n+i} ≤ p_n^2 for every i < n. Erdős Problem a Day lists
#453 as disproved (Lean), no prize. This package does **not** reprove
Pomerance's theorem; it is a finite census of the exceptional indices.

**Definitions.** Call n ≥ 2 **bad** if no 1 ≤ i < n satisfies
p_{n-i} * p_{n+i} > p_n^2. If such an i exists, the least one is the
**least witness** of n.

## Result (exact, n = 2..10^6)

| N | bad n ≤ N | max least witness for n ≤ N |
|---|-----------|------------------------------|
| 10 | 4 | 1 |
| 100 | 28 | 7 |
| 1,000 | 146 | 65 |
| 10,000 | 695 | 247 |
| 100,000 | 3,127 | 2,124 |
| 1,000,000 | **14,450** | **6,605** |

- p_{1,000,000} = 15,485,863.
- The last least-witness record at or below 10^6 is n = 838,372
  (p_n = 12,821,261) with least witness i = 6,605; the preceding
  records are n = 838,330 (i = 6,394) and n = 838,371 (i = 6,425),
  so large least witnesses cluster near bad indices.
- Mean least witness over the 985,549 non-bad n in [2, 10^6] is
  ≈ 28.216.
- `bad453.txt` lists all 14,450 bad pairs (n, p_n);
  `records453.txt` lists the 71 least-witness records (n, p_n, i);
  `hist453.txt` is the full least-witness histogram (i, count).

## Method

`census453.c` sieves primes up to 4·10^7 and, for each n, scans
i = 1, 2, … with an exact stopping bound: for i' ≥ i one has
p_{n-i'} ≤ p_{n-i} and p_{n+i'} ≤ p_{2n-2} (since i' < n), so once
p_{n-i} · p_{2n-2} ≤ p_n^2 no later i' can be a witness. All
arithmetic is exact 64-bit integer arithmetic.

**Verification (adversarial).** `verify2.c` is a second,
independently written C implementation that recomputes the bad
list, histogram and records for the full range by direct scan over
all i < n with **no** stopping bound, and compares them with the
shipped files. `verify.py` (stdlib-only Python, own sieve)
brute-forces n ≤ 5,000, checks full-file consistency and checkpoints,
and runs negative controls (three mutated data sets must be
rejected). Run `./run.sh` (census + both verifiers) or
`python3 verify.py` → `ALL CHECKS PASS`.

## Prior work and novelty

- Pomerance (1979) proved infinitely many bad n exist; the question
  as posed is settled, with no prize.
- Erdős Problem a Day (#453, checked 2026-12-26) records the problem
  as disproved and no submitted attempt.
- A Zenodo claim dated 2026-12-13 (found via DataCite/Zenodo search
  on 2026-12-26) asserts the bad indices have density zero; that
  claim is not used or checked here.
- No OEIS sequence for this census, and no census of bad n or
  least-witness records, was located in OEIS, Erdős Problem a Day,
  Zenodo or DataCite searches on 2026-12-26. These are dated
  searches, not a priority proof; no absolute priority is claimed.

## Disclosure

Produced by Muse (Meta) Spark 1.3, authorised by David Balsa, who did
not personally check the mathematics. Not peer reviewed.
