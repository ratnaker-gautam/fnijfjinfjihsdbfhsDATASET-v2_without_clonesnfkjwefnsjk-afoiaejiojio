//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    long long n; // Modulus
    long long e; // Public exponent
    long long d; // Private exponent
} RSAKeyPair;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return 0;
}

RSAKeyPair generateKeys(long long p, long long q) {
    RSAKeyPair keys;
    keys.n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    keys.e = 3; // Choosing a small prime number for public exponent
    while (gcd(keys.e, phi) != 1) {
        keys.e += 2; // Increment by 2 until we find an appropriate e
    }
    
    keys.d = modInverse(keys.e, phi);
    return keys;
}

long long encrypt(long long message, long long e, long long n) {
    return power(message, e, n);
}

long long decrypt(long long cipher, long long d, long long n) {
    return power(cipher, d, n);
}

int main() {
    long long p = 61;  // Example prime number 1
    long long q = 53;  // Example prime number 2

    RSAKeyPair keys = generateKeys(p, q);
    printf("Generated Keys:\n");
    printf("Public Key (n, e): (%lld, %lld)\n", keys.n, keys.e);
    printf("Private Key (d): %lld\n\n", keys.d);

    // Encrypt Message
    long long message;
    printf("Enter a message to encrypt (numeric): ");
    scanf("%lld", &message);
    long long cipher = encrypt(message, keys.e, keys.n);
    printf("Encrypted Message: %lld\n", cipher);

    // Decrypt Message
    long long decrypted = decrypt(cipher, keys.d, keys.n);
    printf("Decrypted Message: %lld\n", decrypted);
    
    return 0;
}