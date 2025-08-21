//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

long modInverse(long a, long m) {
    long m0 = m, t, q;
    long x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

long power(long x, unsigned long y, long p) {
    long res = 1;
    x = x % p;  

    while (y > 0) {
        if (y & 1)  
            res = (res * x) % p;
        y = y >> 1;  
        x = (x * x) % p; 
    }
    return res;
}

void generateKeys(long *n, long *e, long *d) {
    long p = 61; // Example prime
    long q = 53; // Example prime

    *n = p * q; 

    long phi = (p - 1) * (q - 1); 

    *e = 17; // e must be coprime to phi
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    *d = modInverse(*e, phi);
}

long encrypt(long plaintext, long e, long n) {
    return power(plaintext, e, n);
}

long decrypt(long ciphertext, long d, long n) {
    return power(ciphertext, d, n);
}

void userInteraction() {
    printf("=== RSA Public-Key System ===\n");
    long n, e, d;

    // Generate keys
    generateKeys(&n, &e, &d);
    printf("Public Key: (e: %ld, n: %ld)\n", e, n);
    printf("Private Key: (d: %ld, n: %ld)\n", d, n);
    
    long plaintext;
    printf("Enter a number to encrypt (less than %ld): ", n);
    scanf("%ld", &plaintext);
    if(plaintext >= n) {
        printf("Plaintext must be less than %ld\n", n);
        return;
    }

    long encrypted = encrypt(plaintext, e, n);
    printf("Encrypted: %ld\n", encrypted);

    long decrypted = decrypt(encrypted, d, n);
    printf("Decrypted: %ld\n", decrypted);
}

int main() {
    userInteraction();
    return 0;
}