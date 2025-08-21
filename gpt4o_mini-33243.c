//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long mod_inverse(long long a, long long m) {
    a = a % m;
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1;
}

void generate_keys(long long *n, long long *e, long long *d) {
    long long p = 61; // Prime
    long long q = 53; // Prime
    *n = p * q; // n = p * q
    long long phi = (p - 1) * (q - 1); // Euler's Totient Function

    // Choosing e
    *e = 17; // Common choice for e

    // Ensure e is co-prime with phi
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculating d
    *d = mod_inverse(*e, phi);
}

long long encrypt(long long plaintext, long long e, long long n) {
    long long result = 1;
    plaintext = plaintext % n;
    while (e > 0) {
        if (e % 2 == 1) {
            result = (result * plaintext) % n;
        }
        e = e >> 1; // Dividing by 2
        plaintext = (plaintext * plaintext) % n;
    }
    return result;
}

long long decrypt(long long ciphertext, long long d, long long n) {
    long long result = 1;
    ciphertext = ciphertext % n;
    while (d > 0) {
        if (d % 2 == 1) {
            result = (result * ciphertext) % n;
        }
        d = d >> 1; // Dividing by 2
        ciphertext = (ciphertext * ciphertext) % n;
    }
    return result;
}

int main() {
    long long n, e, d;
    generate_keys(&n, &e, &d);
    
    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld, n: %lld)\n", d, n);

    long long plaintext;
    printf("Enter plaintext (as an integer): ");
    scanf("%lld", &plaintext);

    long long ciphertext = encrypt(plaintext, e, n);
    printf("Ciphertext: %lld\n", ciphertext);

    long long decrypted = decrypt(ciphertext, d, n);
    printf("Decrypted plaintext: %lld\n", decrypted);

    if (plaintext == decrypted) {
        printf("Success: Decrypted text matches the original!\n");
    } else {
        printf("Failure: Decrypted text does not match the original.\n");
    }

    return 0;
}