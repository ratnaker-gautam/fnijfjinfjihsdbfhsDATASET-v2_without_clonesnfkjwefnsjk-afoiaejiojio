//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    long long n; // modulus
    long long e; // public exponent
    long long d; // private exponent
} RSAKeyPair;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long modInverse(long long a, long long m) {
    long long m0 = m, t, q;
    long long x0 = 0, x1 = 1;
    
    if (m == 1) return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

long long power(long long x, unsigned long long y, long long p) {
    long long res = 1; // Initialize result
    x = x % p;
    
    while (y > 0) {
        if (y & 1) res = (res * x) % p; // If y is odd, multiply x with result
        y = y >> 1; // y = y / 2
        x = (x * x) % p; // Change x to x^2
    }
    
    return res;
}

RSAKeyPair generateKeyPair(long long p, long long q) {
    RSAKeyPair pair;
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    long long e = 65537; // Common choice for e
    while (gcd(e, phi) != 1) {
        e++;
    }

    pair.n = n;
    pair.e = e;
    pair.d = modInverse(e, phi);
    return pair;
}

long long encrypt(long long plain, long long e, long long n) {
    return power(plain, e, n);
}

long long decrypt(long long cipher, long long d, long long n) {
    return power(cipher, d, n);
}

void printKeyPair(RSAKeyPair pair) {
    printf("Public Key: (n: %lld, e: %lld)\n", pair.n, pair.e);
    printf("Private Key: (n: %lld, d: %lld)\n", pair.n, pair.d);
}

int main() {
    srand(time(NULL));
    long long p = 61; // Example prime 1
    long long q = 53; // Example prime 2

    RSAKeyPair keyPair = generateKeyPair(p, q);
    printKeyPair(keyPair);

    long long plainText = 42; // Sample plaintext
    printf("Plaintext: %lld\n", plainText);

    long long cipherText = encrypt(plainText, keyPair.e, keyPair.n);
    printf("Ciphertext: %lld\n", cipherText);

    long long decryptedText = decrypt(cipherText, keyPair.d, keyPair.n);
    printf("Decrypted Text: %lld\n", decryptedText);
    
    return 0;
}