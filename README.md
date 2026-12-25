# Erdős Problem #976 — exact finite census for f(x) = x² + 1 up to 10⁸

**Partial result only.** This does not solve Erdős Problem #976, does not prove
any asymptotic bound, and is not a prize claim.

## Problem

For irreducible f ∈ ℤ[x] of degree d ≥ 2, let F_f(n) be the greatest prime
divisor of ∏_{1≤m≤n} f(m), equivalently max_{1≤m≤n} P⁺(f(m)). Estimate F_f(n);
in particular is F_f(n) ≫ n^{1+c} for some c > 0, or even ≫ n^d?
(erdosproblems.com/976, checked 2026-12-24; listed open, research-open in
Formal Conjectures.)

## What was computed

Exact P⁺(m²+1) for every 1 ≤ m ≤ 10⁸, hence exact F_{x²+1}(n) for all
n ≤ 10⁸. This extends the exact table through 10⁶ in the July 2026 working
report (erdosproblemaday.com/report/976) by a factor 100 in range.

Headline values (full log in `results.log`):

| n | exact F_{x²+1}(n) | witness m |
|---|---|---|
| 10⁶ | 999920001601 | 999960 |
| 10⁷ | 99999200001601 | 9999960 |
| 10⁸ | 9999993200001157 | 99999966 |

(Each endpoint value equals witness²+1 and is prime.)

- Record setters (strict increases of F) through 10⁸: **3,954,182**.
- Longest constant-record plateau: [40,517,520, 40,517,865], length 346.
- Sharp minimum of F(n)/n² on [10⁷, 10⁸]:
  **111862902228677/111867492488049 = 0.999958966995059…**,
  attained at n = 10,576,743 (record witness m = 10,576,526).
  Hence F_{x²+1}(n) ≥ 0.999958966995059·n² for every integer
  10⁷ ≤ n ≤ 10⁸, and the constant is sharp on that finite interval.
- FNV-1a64 digest over all (m, P⁺(m²+1)) pairs, 1 ≤ m ≤ 10⁸:
  `38d35613e272d5c1`.
- `records.csv.gz`: all 3,954,182 record pairs (m, P⁺(m²+1)).

## Method and exactness

Segmented division: for each block of m, divide m²+1 by every prime
p ≤ 10⁸ with p = 2 or p ≡ 1 (mod 4) (the only primes that can divide a
number of the form m²+1), using the two roots of x² ≡ −1 (mod p), computed
and verified in-program. After division, a residual r > 1 must be prime:
any prime divisor q of r divides m²+1, so q = 2 or q ≡ 1 (mod 4); if
q ≤ 10⁸ it was already divided out; if q > 10⁸ ≥ m and r composite, then
r ≥ q² > 10¹⁶ ≥ m²+1 ≥ r, contradiction (the boundary case is excluded
since q > 10⁸ implies q² > 10¹⁶ ≥ m²+1 with equality impossible as
m ≤ 10⁸ gives m²+1 ≤ 10¹⁶+1 < q² for q ≥ 10⁸+1... precisely q > 10⁸
gives q² > 10¹⁶, and r | m²+1 ≤ 10¹⁶+1; r composite with both factors
> 10⁸ would exceed 10¹⁶ and could only be 10¹⁶+1 = 101·9900990099009901,
whose small factor 101 ≤ 10⁸ would have been divided out). So
P⁺(m²+1) = max(largest divided prime, residual) exactly. No floating
point is used anywhere; ratio minima are compared by integer
cross-multiplication.

## Reproduce

```
gcc -O2 -o census976 census976.c -lm
nice -n 10 ./census976 100000000 2000000 records.csv
python3 verify976.py records.csv 20000 99999966 9999993200001157
```

Validation against prior work: at N = 10⁶ the program reproduces the July
2026 report exactly — F(10⁶) = 999920001601 at m = 999960, 54,111 records,
plateau [840904, 841115], and all six sharp min-ratio intervals.

## Novelty check (2026-12-24)

erdosproblems.com/976 open; Formal Conjectures research-open. December 2026
Zenodo work on P⁺(n²+1) is analytic (positive proportion with
P⁺(n²+1) > n^{1.34571537}, Zenodo 25060256), not an exact F table. OEIS
A014442 is P⁺(n²+1) termwise with a short b-file. No exact F_{x²+1} table
beyond 10⁶ was found in OEIS, Zenodo/DataCite, or December 2026 claims.
This is a search report, not a proof that no such table exists.

## Disclosure

Computed with AI assistance: Muse (Meta) Spark 1.3 wrote and ran the code
and checks, commissioned and authorized by David Balsa, who did not
personally verify the mathematics. No peer review. See SUBMISSION.md.
