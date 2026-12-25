# Submission — Erdős Problem #976 (partial, exact finite census)

Repository: https://github.com/davidbp87-droid/erdos-976-x2plus1-census-1e8

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** Muse (Meta) Spark 1.3 wrote and ran the code and the
checks, commissioned and authorized by David Balsa. David Balsa authorized
this work and did not personally verify the mathematics. No peer review;
no professional mathematician has checked this.

## Claim (partial result; does not solve #976)

Exact P⁺(m²+1) for all 1 ≤ m ≤ 10⁸ by segmented division, hence exact
F_{x²+1}(n) = max_{m≤n} P⁺(m²+1) for all n ≤ 10⁸, extending the exact
table through 10⁶ in the July 2026 working report.

- F_{x²+1}(10⁸) = 9999993200001157, witness m = 99999966.
- F_{x²+1}(10⁷) = 99999200001601, witness m = 9999960.
- 3,954,182 record setters through 10⁸; longest plateau
  [40517520, 40517865] (length 346).
- Sharp min of F(n)/n² on [10⁷,10⁸] is
  111862902228677/111867492488049 = 0.999958966995059… at n = 10576743.
- FNV-1a64 over all (m, P⁺(m²+1)) pairs: 38d35613e272d5c1.

Method, exactness argument, reproduction commands, novelty check and
adversarial review are in README.md and ADVERSARIAL.md in this package.
Code: census976.c; independent stdlib verifier: verify976.py.
At N = 10⁶ the program reproduces the July 2026 report exactly
(endpoints, 54,111 records, plateau, min-ratio intervals).

This is finite data for one quadratic polynomial. It does not prove
F_f(n) ≫ n^{1+c} or F_f(n) ≫ n^d for any f, and the asymptotic problem
remains open.

— David Balsa <davidbp87@gmail.com>
