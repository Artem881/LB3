#include "pch.h"
#define RSADYNAMICLIBRARY_EXPORTS
#include "RsaInterface.h"
#include <intrin.h>

bool IsPrime(unsigned long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (unsigned long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

unsigned long long GetGCD(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

unsigned long long FindModInverse(unsigned long long e, unsigned long long phi) {
    long long t = 0, newt = 1;
    long long r = phi, newr = e;

    while (newr != 0) {
        long long quotient = r / newr;
        long long tempT = t; t = newt; newt = tempT - quotient * newt;
        long long tempR = r; r = newr; newr = tempR - quotient * newr;
    }
    if (r > 1) return 0;
    if (t < 0) t = t + phi;
    return (unsigned long long)t;
}

unsigned long long SafePowerMod(unsigned long long base, unsigned long long exp, unsigned long long mod) {
    unsigned long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp & 1) {
            unsigned long long high, low;
            low = _umul128(result, base, &high);

            unsigned long long rem;
            _udiv128(high, low, mod, &rem);
            result = rem;
        }
        exp = exp >> 1;

        unsigned long long high_b, low_b;
        low_b = _umul128(base, base, &high_b);

        unsigned long long rem_b;
        _udiv128(high_b, low_b, mod, &rem_b);
        base = rem_b;
    }
    return result;
}

bool GenerateRSAKeyPair(unsigned long long p, unsigned long long q,
    unsigned long long& n, unsigned long long& e, unsigned long long& d) {
    if (!IsPrime(p) || !IsPrime(q) || p == q) return false;

    n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);

    e = 65537;
    if (e >= phi || GetGCD(e, phi) != 1) {
        e = 3;
        while (e < phi && GetGCD(e, phi) != 1) { e += 2; }
    }

    d = FindModInverse(e, phi);
    return (d != 0);
}

unsigned long long RSACoreTransform(unsigned long long data, unsigned long long key, unsigned long long n) {
    return SafePowerMod(data, key, n);
}