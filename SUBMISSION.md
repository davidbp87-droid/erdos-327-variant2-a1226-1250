# Submission summary — Erdős #327 variant 2, a(1226..1250)

Finite computational PARTIAL result; not a solution of #327, no
emerald/diamond, no prize eligibility. #592 untouched.

Claim: for a(n) = max{|S| : S ⊆ {1,…,n}, distinct x,y ∈ S ⇒ (x+y) ∤ 2xy}
(OEIS A398582), the exact values for 1226 ≤ n ≤ 1250 are
844, 845, 846, 847, 847, 848, 848, 849, 850, 851, 851, 852, 853, 854, 855,
856, 856, 857, 858, 858, 859, 859, 860, 861, 862.
This extends EPAD g9hxcs (VERIFIED, a(1201..1225), a(1225)=843) and the
OEIS b-file (to n=1200, a(1200)=829) by 25 terms. No values n ≥ 1251 claimed.

Method: CP-SAT witnesses at increment steps; exact branch-and-reduce MIS
decision solver (code/mis.c) for plateau upper bounds and the a(1225)
control; direct + independent verification with negative controls
(code/verify.py, code/verify2.py); solver controls a(500)=350,
a(1200)=829, a(1225)=843. No formal UNSAT certificate exported — see
README limitations. Novelty checked 28 Dec 2026 before computing and
before publishing (OEIS terms/b-file/Links, Zenodo/DataCite, EPAD/teorth,
Dec-2026 claims); negative search ≠ priority.

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Disclosure: Muse (Meta) Spark 1.3; David authorised publication but did
not personally check the mathematics; no peer review.
