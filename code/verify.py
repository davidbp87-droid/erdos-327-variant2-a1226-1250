#!/usr/bin/env python3
"""Verify witnesses/values for Erdos #327 variant 2 (OEIS A398582 extension).
Direct definition check: S subset of {1..n}, no distinct x,y in S with (x+y)|2xy.
Includes negative controls that must be rejected."""
import json, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
vals = {int(k): v for k, v in json.load(open(os.path.join(ROOT, 'data/values.json'))).items()}
wits = {int(k): v for k, v in json.load(open(os.path.join(ROOT, 'data/witnesses.json'))).items()}

def check(n, S, claimed):
    if len(S) != claimed: return False, 'size mismatch'
    if len(set(S)) != len(S): return False, 'duplicate'
    if any((not isinstance(x, int)) or x < 1 or x > n for x in S): return False, 'out of range'
    ss = sorted(S)
    for i, x in enumerate(ss):
        for y in ss[i+1:]:
            if (2*x*y) % (x+y) == 0:
                return False, f'forbidden pair {x},{y}'
    return True, 'ok'

def main():
    ns = sorted(vals)
    assert ns == list(range(1225, 1251)), ns
    assert vals[1225] == 843
    for n in ns:
        ok, msg = check(n, wits[n], vals[n])
        print(n, vals[n], ok, msg)
        assert ok, (n, msg)
        if n > 1225:
            assert vals[n] - vals[n-1] in (0, 1), (n, vals[n], vals[n-1])
    # negative controls (must all be rejected)
    n = 1250; S = list(wits[n])
    bad = []
    bad.append(('inflated claim', n, S, vals[n] + 1))
    bad.append(('duplicate', n, S[:-1] + [S[0]], vals[n]))
    bad.append(('out of range', n, S[:-1] + [n + 1], vals[n]))
    # insert a forbidden partner: find x in S, y not in S with (x+y)|2xy, swap y in keeping size
    Sset = set(S); done = False
    for x in S:
        for y in range(1, n + 1):
            if y not in Sset and (2*x*y) % (x+y) == 0:
                T = [z for z in S if z != S[-1]] + [y] if S[-1] != x else [z for z in S if z != S[0]] + [y]
                if x in T:
                    bad.append(('forbidden pair inserted', n, T, vals[n])); done = True; break
        if done: break
    assert done
    for name, nn, SS, cc in bad:
        ok, msg = check(nn, SS, cc)
        print('negative control:', name, 'rejected' if not ok else 'ACCEPTED (BUG)', msg)
        assert not ok, name
    print('VERIFY PASS', len(ns), 'values', vals[1226], '..', vals[1250])
if __name__ == '__main__':
    main()
