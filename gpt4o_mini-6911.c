//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long mod_inverse(long long e, long long phi) {
    long long m0 = phi, t, q;
    long long x0 = 0, x1 = 1;

    if (phi == 1) return 0;

    while (e > 1) {
        q = e / phi;
        t = phi;

        phi = e % phi;
        e = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;

    return x1;
}

long long power(long long x, unsigned long long y, long long p) {
    long long res = 1;
    x = x % p;

    while (y > 0) {
        if (y & 1) res = (res * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return res;
}

void generate_keys(long long *n, long long *e, long long *d) {
    long long p = 61; // A prime number for simplicity
    long long q = 53; // A second prime number
    *n = p * q;
    long long phi = (p - 1) * (q - 1);

    *e = 17; // Public exponent
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    *d = mod_inverse(*e, phi);
}

long long encrypt(long long message, long long e, long long n) {
    return power(message, e, n);
}

long long decrypt(long long cipher, long long d, long long n) {
    return power(cipher, d, n);
}

int main() {
    long long n, e, d;
    generate_keys(&n, &e, &d);

    printf("Public Key: (e: %lld, n: %lld)\n", e, n);
    printf("Private Key: (d: %lld, n: %lld)\n", d, n);

    long long message;
    printf("Enter a message to encrypt (numeric value): ");
    scanf("%lld", &message);

    long long cipher = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", cipher);

    long long decrypted_message = decrypt(cipher, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    if (decrypted_message == message) {
        printf("The original message has been successfully retrieved. All is peaceful!\n");
    } else {
        printf("There was a discrepancy in message retrieval.\n");
    }

    return 0;
}