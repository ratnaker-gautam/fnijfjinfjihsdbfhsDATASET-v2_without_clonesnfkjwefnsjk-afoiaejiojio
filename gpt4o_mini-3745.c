//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long modInverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

long long powMod(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

void generateKeys(long long *e, long long *d, long long *n) {
    long long p = 61; // Prime 1
    long long q = 53; // Prime 2

    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choosing a random e
    *e = 17; // Must be coprime to phi and 1 < e < phi

    // Calculate d
    *d = modInverse(*e, phi);
}

long long encrypt(long long plainText, long long e, long long n) {
    return powMod(plainText, e, n);
}

long long decrypt(long long cipherText, long long d, long long n) {
    return powMod(cipherText, d, n);
}

int main() {
    long long e, d, n, plainText, cipherText, decryptedText;

    generateKeys(&e, &d, &n); // Generate public and private keys
    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d): %lld\n\n", d);

    printf("Enter a number to encrypt (less than %lld): ", n);
    scanf("%lld", &plainText);

    cipherText = encrypt(plainText, e, n); // Encrypt the plaintext
    printf("Encrypted Text: %lld\n", cipherText);

    decryptedText = decrypt(cipherText, d, n); // Decrypt the ciphertext
    printf("Decrypted Text: %lld\n", decryptedText);

    if (plainText == decryptedText) {
        printf("Success! The decrypted text matches the original plaintext.\n");
    } else {
        printf("Error! The decrypted text does not match the original plaintext.\n");
    }

    return 0;
}