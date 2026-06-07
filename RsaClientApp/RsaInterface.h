#pragma once

#ifdef RSADYNAMICLIBRARY_EXPORTS
#define RSA_API __declspec(dllexport)
#else
#define RSA_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

    RSA_API bool IsPrime(unsigned long long n);

    RSA_API unsigned long long GetGCD(unsigned long long a, unsigned long long b);

    RSA_API unsigned long long FindModInverse(unsigned long long e, unsigned long long phi);

    RSA_API unsigned long long SafePowerMod(unsigned long long base, unsigned long long exp, unsigned long long mod);

    RSA_API bool GenerateRSAKeyPair(unsigned long long p, unsigned long long q,
        unsigned long long& n, unsigned long long& e, unsigned long long& d);

    RSA_API unsigned long long RSACoreTransform(unsigned long long data, unsigned long long key, unsigned long long n);

#ifdef __cplusplus
}
#endif