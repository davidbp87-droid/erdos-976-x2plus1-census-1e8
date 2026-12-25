# Adversarial review — Erdős #976 census

Reviewer role: independent check of the claim as stated (finite, partial).

## Objections considered

1. **Residual primality.** The exactness argument is in README.md. Edge case
   r = 10¹⁶+1 composite with both factors > 10⁸: impossible since
   10¹⁶+1 = 101 × 9900990099009901 and 101 ≡ 1 (mod 4) is in the sieving
   set, so it would have been divided out. In general a composite residual
   needs a prime factor q ≤ sqrt(r) ≤ sqrt(10¹⁶+1) ≈ 10⁸, and every such
   q dividing m²+1 is 2 or 1 mod 4, hence sieved. Sound.
2. **Roots of −1 mod p.** Computed via a^{(p−1)/4} for a quadratic
   nonresidue a and asserted r² ≡ −1 (mod p) in-program for every p.
   A wrong root would abort the run, not silently corrupt.
3. **Missing prime divisors p ≡ 3 (mod 4).** Such p never divide m²+1
   (else −1 would be a quadratic residue mod p). Standard.
4. **Overflow.** m ≤ 10⁸, m²+1 ≤ 10¹⁶+1 < 2⁶³. All arithmetic uint64.
   Ratio comparisons use unsigned __int128 cross-multiplication.
5. **Chunk boundaries.** Blocks are [L, R) covering [1, 10⁸] exactly;
   record/plateau state carries across blocks. The N = 10⁶ and N = 10⁷
   runs agree with the July 2026 report and with the prefix of the 10⁸ run
   (records through 10⁷: 456,363 in both).
6. **Independent implementation.** verify976.py (stdlib only) factors
   m²+1 by trial division for m ≤ 20,000 and compares the full record
   list prefix; it also factors the final witness 99999966²+1 and checks
   F = 9999993200001157 is prime (deterministic Miller–Rabin for 64-bit).
   Negative controls (tampered record, tampered F) are detected.
7. **Overclaim risk.** The result is a finite table for one polynomial.
   It does not prove F_{x²+1}(n) ≫ n², still less the general problem.
   README and SUBMISSION state this explicitly. Record count is
   consistent with known prime values of m²+1 (Wolf's tables), so no
   "new prime" is claimed.

## Verdict

Finite claim stands as stated: exact F_{x²+1}(n) for n ≤ 10⁸ with the
headline values in README.md. Class: **partial (exact finite census)**.
No solver-trusted or conditional component.
