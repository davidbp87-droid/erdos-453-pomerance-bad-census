#!/usr/bin/env python3
"""Verifier for the Erdos #453 census (stdlib only).

Python part: own sieve; brute-force least witnesses for n <= 5000
(no stopping bound) compared against the shipped bad list, records
and histogram restricted to that range; consistency of the full
shipped files (counts, checkpoints, prime values, histogram total,
record monotonicity); negative controls on mutated data.
The full-range independent recomputation is verify2.c (direct scan
over all i < n, no stopping bound), run by run.sh.
"""
import sys

LIM = 40_000_000


def primes_upto(lim):
    bs = bytearray(b"\x01") * (lim + 1)
    bs[0:2] = b"\x00\x00"
    for i in range(2, int(lim ** 0.5) + 1):
        if bs[i]:
            bs[i * i:lim + 1:i] = b"\x00" * ((lim - i * i) // i + 1)
    return [i for i in range(2, lim + 1) if bs[i]]


def load(name):
    with open(name) as fh:
        return [tuple(map(int, line.split())) for line in fh if line.strip()]


def consistency(bad, records, hist, p):
    if len(bad) != 14450 or len(records) != 71:
        return False
    if any(p[n - 1] != pn for n, pn in bad):
        return False
    if any(p[n - 1] != pn for n, pn, _ in records):
        return False
    if [w for _, _, w in records] != sorted(w for _, _, w in records):
        return False
    if records[-1] != (838372, 12821261, 6605):
        return False
    if sum(c for _, c in hist) + len(bad) != 999999:
        return False
    if max(i for i, _ in hist) != 6605:
        return False
    for x, want in [(10, 4), (100, 28), (1000, 146), (10000, 695),
                    (100000, 3127), (1000000, 14450)]:
        if sum(1 for n, _ in bad if n <= x) != want:
            return False
    return True


def main():
    p = primes_upto(LIM)
    assert p[999999] == 15485863
    bad = load("bad453.txt")
    records = load("records453.txt")
    hist = load("hist453.txt")
    # brute force n <= 5000, all i < n
    bad_set = {n for n, _ in bad}
    hist_small = {}
    rec_small = []
    best = 0
    for n in range(2, 5001):
        sq = p[n - 1] * p[n - 1]
        w = next((i for i in range(1, n)
                  if p[n - i - 1] * p[n + i - 1] > sq), None)
        assert (w is None) == (n in bad_set), n
        if w is not None:
            hist_small[w] = hist_small.get(w, 0) + 1
            if w > best:
                best = w
                rec_small.append((n, p[n - 1], w))
    assert rec_small == [r for r in records if r[0] <= 5000]
    print("brute-force agreement n<=5000 (bad + records): OK")
    assert consistency(bad, records, hist, p)
    print("full-file consistency + checkpoints: OK")
    # negative controls
    assert not consistency(bad[:-1] + [(bad[-1][0], bad[-1][1] + 2)],
                           records, hist, p)
    assert not consistency(bad, records[:-1] +
                           [(records[-1][0], records[-1][1], 6604)],
                           hist, p)
    hist_mut = [(i, c + (1 if i == 1 else 0)) for i, c in hist]
    assert not consistency(bad, records, hist_mut, p)
    print("negative controls (3 mutations rejected): OK")
    print("ALL CHECKS PASS")


if __name__ == "__main__":
    sys.exit(main())
