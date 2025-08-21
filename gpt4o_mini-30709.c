//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int modInverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0)
        x1 += m0;

    return x1;
}

int powerMod(int base, int exponent, int modulus) {
    int result = 1;
    base = base % modulus;

    while (exponent > 0) {
        if ((exponent & 1) == 1) // If exponent is odd
            result = (result * base) % modulus;
        exponent = exponent >> 1; // Divide exponent by 2
        base = (base * base) % modulus;
    }
    return result;
}

void generateKeys(int *e, int *d, int *n) {
    int p = 61; // Example prime number
    int q = 53; // Example prime number
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    *e = 17; // Public exponent (must be coprime to phi)
    while (gcd(*e, phi) != 1) {
        ++(*e);
    }

    *d = modInverse(*e, phi); // Private exponent
}

int encrypt(int msg, int e, int n) {
    return powerMod(msg, e, n);
}

int decrypt(int c, int d, int n) {
    return powerMod(c, d, n);
}

int main() {
    int e, d, n;
    generateKeys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    int msg = 65; // Example plaintext message
    printf("Original Message: %d\n", msg);

    int encrypted = encrypt(msg, e, n);
    printf("Encrypted Message: %d\n", encrypted);

    int decrypted = decrypt(encrypted, d, n);
    printf("Decrypted Message: %d\n", decrypted);

    return 0;
}