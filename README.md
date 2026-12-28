# Erdős Problem #327, variant 2 — exact values a(1226..1250) (OEIS A398582)

**Author:** David Balsa <davidbp87@gmail.com>
**Date:** 28 December 2026
**Status:** finite computational PARTIAL result. This is **not** a solution of
Erdős Problem #327, not an emerald/diamond, and not eligible for any prize
(no prize for #327 was found in the sources checked; in any case a finite
table extension would not solve the problem).

## Disclosure

- Produced with **Muse (Meta) Spark 1.3**.
- David Balsa authorised publication but **did not personally check the
  mathematics**.
- **No peer review.** Consent to publish: yes.

## Problem

Erdős Problem #327 (erdosproblems.com/327) asks, first, whether
A ⊆ {1,…,N} with a+b ∤ ab for distinct a,b ∈ A can be substantially larger
than the odd numbers, and second, whether a+b ∤ 2ab for distinct a,b ∈ A
forces |A| = o(N). The asymptotic questions have been answered by others
(Sawin 2026; Della Pietra 2026: positive density in both variants; see also
Liu's upper bounds). This package only extends the exact finite table for
the second variant.

Define

  a(n) = max{ |S| : S ⊆ {1,…,n}, distinct x,y ∈ S ⇒ (x+y) ∤ 2xy }

(OEIS A398582). Equivalently a(n) is the independence number of the graph
on {1,…,n} with edges {x,y}, x<y, (x+y) | 2xy.

## Prior frontier

- OEIS A398582 b-file: n = 1..1200, a(1200) = 829 (checked 28 Dec 2026:
  terms, b-file and Links).
- Erdős Problem a Day submission g9hxcs (VERIFIED): exact a(1201..1225),
  ending a(1223)=a(1224)=a(1225)=843, explicitly claiming no values for
  n ≥ 1226.
- Novelty checks on 28 Dec 2026 before computing and again before
  publishing (OEIS A398582 terms/b-file/Links, Zenodo/DataCite,
  EPAD/teorth/erdosproblems.ai, December-2026 claims) located no exact
  values beyond n=1225. A negative search does **not** prove priority.

## Result

25 new exact terms:

| n | a(n) | n | a(n) | n | a(n) | n | a(n) | n | a(n) |
|---|------|---|------|---|------|---|------|---|------|
|1226|844|1231|848|1236|851|1241|856|1246|859|
|1227|845|1232|848|1237|852|1242|856|1247|859|
|1228|846|1233|849|1238|853|1243|857|1248|860|
|1229|847|1234|850|1239|854|1244|858|1249|861|
|1230|847|1235|851|1240|855|1245|858|1250|862|

No values for n ≥ 1251 are claimed. No claim about asymptotic density,
uniqueness, or structure of optimal sets.

## Method

Induction from a(1225)=843 (witness in `data/witnesses.json`; upper bound
recomputed here, see below). For each n = 1226..1250, a(n) ∈ {a(n−1),
a(n−1)+1}.

- **Lower bounds / witnesses:** OR-Tools CP-SAT feasibility
  (`code/lower_bounds_cpsat.py`, edge + triangle constraints, target
  a(n−1)+1) produced explicit optimal-size witnesses at every increment
  step; plateau steps reuse the previous witness. All witnesses are in
  `data/witnesses.json` and are checked directly against the definition
  by `code/verify.py`.
- **Upper bounds at plateau steps** (n = 1230, 1232, 1236, 1242, 1245,
  1247, and the base control n = 1225): exact branch-and-reduce
  maximum-independent-set decision solver `code/mis.c` (degree-0/1,
  degree-2 folding, degree-2 triangle, clique-neighbourhood and
  domination reductions; component splitting; greedy clique-cover bound)
  proved α(G_n) < a(n−1)+1 in each case. Logs in `logs/`.
  All computations were run with `nice -n 10`, checkpointed per decision
  (one log file per (n,K) pair).

## Verification

- `code/verify.py`: direct-definition check of every witness and value,
  monotonicity/increment check, and negative controls (inflated claim,
  duplicate, out-of-range, inserted forbidden pair — all rejected).
- `code/verify2.py` (independent second implementation): edge set at
  n=1250 rebuilt via the algebraic characterisation
  (x=ga, y=gb, gcd(a,b)=1 ⇒ (x+y)|2xy iff (a+b)|2g) agrees with direct
  divisibility (1938 edges); witnesses rechecked against that edge set;
  exact a(n) by plain branch-and-bound for n ∈ {30,40,50,64,80,100,120}
  gives 22,31,38,49,60,73,85, matching the known controls a(64)=49,
  a(100)=73.
- Solver controls: `mis` reproduces a(500)=350 (decision 350 SAT /
  351 UNSAT; 350 is the value quoted on the erdosproblems.com #327
  thread) and a(1225)=843 (844 UNSAT, `logs/1225_844.log`), matching
  OEIS/EPAD; a(1200)=829 was also reproduced (830 UNSAT) during the
  session. Note the exact solver also caught two increments
  (a(1249)=861, a(1250)=862) that a 25-second CP-SAT feasibility run had
  initially missed (UNKNOWN); witnesses were then found by longer
  CP-SAT runs.
- **Limitation:** no formal proof certificate (LRAT/DRAT or checked
  branch tree) is exported for the plateau upper bounds; they rest on the
  exact branch-and-reduce implementation `code/mis.c`, its controls
  above, and independent witness/edge verification. CP-SAT did not prove
  any plateau UNSAT within the time limits tried (UNKNOWN), so it is used
  only for witnesses.

## Reproduce

```
./run.sh          # verify.py + verify2.py + solver controls (fast)
# plateau upper bounds (each minutes; nice -n 10):
gcc -O3 -march=native -o mis code/mis.c
ulimit -s unlimited; nice -n 10 ./mis 1230 848   # etc., see logs/
```

`SHA256SUMS` covers all files in this package.

## References

- T. F. Bloom, Erdős Problem #327, https://www.erdosproblems.com/327
- OEIS A398582 (b-file to n=1200, a(1200)=829); A384927 (variant 1).
- Erdős Problem a Day, submission g9hxcs (VERIFIED), exact a(1201..1225).
- W. Sawin, Sets of unit fractions without two members whose average is a
  unit fraction, arXiv:2607.15419 (2026).
- D. Della Pietra, A positive-density improvement over the odd numbers in
  Erdős Problem 327 (2026).
- Y. L. Liu, Upper bounds for Erdős Problem #327 and its k-variant (2026).
