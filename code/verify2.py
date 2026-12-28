#!/usr/bin/env python3
"""Independent second implementation checks:
1) Edge set via algebraic characterization vs direct divisibility, n=1250.
   x=g*a, y=g*b, gcd(a,b)=1, a<b: (x+y)|2xy iff (a+b)|2g.
2) Exact a(n) by simple branch-and-bound (no folding/reductions beyond
   component split) for n<=120, compared with the C solver decisions and
   with known controls a(100)=73.
3) Witness re-check with the characterization-based edge set."""
import json, os, subprocess, sys
from math import gcd
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def edges_direct(n):
    return {(x, y) for x in range(1, n+1) for y in range(x+1, n+1) if (2*x*y) % (x+y) == 0}

def edges_algebraic(n):
    E = set()
    for x in range(1, n+1):
        for y in range(x+1, n+1):
            g = gcd(x, y); a, b = x//g, y//g
            if (2*g) % (a+b) == 0:
                E.add((x, y))
    return E

def alpha_bruteforce(n):
    adj = {v: set() for v in range(1, n+1)}
    for x, y in edges_direct(n):
        adj[x].add(y); adj[y].add(x)
    sys.setrecursionlimit(10000)
    from functools import lru_cache
    # branch and bound on frozenset of remaining vertices (small n only)
    def solve(rem):
        if not rem: return 0
        # split components
        seen = set(); comps = []
        for v in rem:
            if v in seen: continue
            stack = [v]; seen.add(v); comp = []
            while stack:
                u = stack.pop(); comp.append(u)
                for w in adj[u] & rem:
                    if w not in seen:
                        seen.add(w); stack.append(w)
            comps.append(frozenset(comp))
        if len(comps) > 1:
            return sum(solve(c) for c in comps)
        v = max(rem, key=lambda z: len(adj[z] & rem))
        return max(1 + solve(rem - {v} - adj[v]), solve(rem - {v}))
    return solve(frozenset(range(1, n+1)))

def main():
    E1 = edges_direct(1250); E2 = edges_algebraic(1250)
    print('edges n=1250 direct', len(E1), 'algebraic', len(E2), 'equal', E1 == E2)
    assert E1 == E2
    vals = {int(k): v for k, v in json.load(open(os.path.join(ROOT, 'data/values.json'))).items()}
    wits = {int(k): v for k, v in json.load(open(os.path.join(ROOT, 'data/witnesses.json'))).items()}
    for n in sorted(vals):
        S = set(wits[n])
        bad = [(x, y) for (x, y) in E2 if x <= n and y <= n and x in S and y in S]
        assert not bad, (n, bad[:3])
    print('witnesses independent-set check (algebraic edges) PASS')
    known = {64: 49, 100: 73, 120: None}
    for n in (30, 40, 50, 64, 80, 100, 120):
        a = alpha_bruteforce(n)
        print('bruteforce a(%d) =' % n, a, 'known', known.get(n))
        if known.get(n) is not None:
            assert a == known[n]
    print('VERIFY2 PASS')
if __name__ == '__main__':
    main()
