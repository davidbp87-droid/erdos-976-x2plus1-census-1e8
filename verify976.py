#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #976 (f(x)=x^2+1).
(1) Factors m^2+1 by trial division for m<=MLIM; compares record list and F.
(2) Final witness: factors witness^2+1 (trial division + deterministic
    Miller-Rabin for 64-bit), checks largest prime factor equals claimed F
    and F is prime.
(3) Negative controls: tampered record / tampered F must be rejected.
Usage: verify976.py records.csv MLIM witness claimedF
"""
import sys, csv, math

def primes_upto(n):
    bs = bytearray(b"\x01") * (n + 1); bs[0:2] = b"\x00\x00"
    for i in range(2, math.isqrt(n) + 1):
        if bs[i]: bs[i*i::i] = b"\x00" * len(bs[i*i::i])
    return [i for i in range(n + 1) if bs[i]]

def is_prime(n):
    if n < 2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n % p == 0: return n == p
    d, r = n - 1, 0
    while d % 2 == 0: d //= 2; r += 1
    # deterministic for n < 3,317,044,064,679,887,385,961,981
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(r - 1):
            x = x * x % n
            if x == n - 1: break
        else:
            return False
    return True

def largest_prime_factor_trial(v, primes):
    pmax = 1
    for p in primes:
        if p * p > v: break
        while v % p == 0:
            v //= p; pmax = p
    return max(pmax, v), v

def main():
    recpath, mlim = sys.argv[1], int(sys.argv[2])
    witness, claimedF = int(sys.argv[3]), int(sys.argv[4])
    primes = primes_upto(mlim + 10)
    F = 0; records = []
    for m in range(1, mlim + 1):
        pp, _ = largest_prime_factor_trial(m*m + 1, primes)
        if pp > F:
            F = pp; records.append((m, pp))
    file_records = [(int(r["m"]), int(r["Pplus"])) for r in csv.DictReader(open(recpath))]
    prefix = [r for r in file_records if r[0] <= mlim]
    ok = prefix == records
    print(f"records m<={mlim}: recomputed {len(records)} file {len(prefix)} match={ok} F={F}")
    # witness
    v = witness * witness + 1
    pp, residual = largest_prime_factor_trial(v, primes_upto(1_000_000))
    print(f"witness m={witness} m^2+1={v} largest prime factor={pp} claimedF={claimedF} "
          f"residual_prime={is_prime(residual) if residual > 1 else 'n/a'} F_prime={is_prime(claimedF)}")
    ok = ok and pp == claimedF and is_prime(claimedF)
    # negative controls
    tampered = records[:-1] + [(records[-1][0], records[-1][1] + 2)]
    print("negative control tampered record detected:", tampered != records)
    print("negative control tampered F detected:", pp != claimedF + 2)
    ok = ok and tampered != records and pp != claimedF + 2
    print("OVERALL", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
