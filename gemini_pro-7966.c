//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int n;
    int e;
    int d;
} rsa_key;

rsa_key generate_keys(int p, int q) {
    int n = p * q;
    int phi_n = (p - 1) * (q - 1);
    int e = 3;
    while (e < phi_n && gcd(e, phi_n) != 1)
        e += 2;
    int d = modinv(e, phi_n);
    return (rsa_key){n, e, d};
}

int gcd(int a, int b) {
    while (b != 0) {
        int t = a;
        a = b;
        b = t % b;
    }
    return a;
}

int modinv(int a, int m) {
    int r0 = a, r1 = m, t0 = 0, t1 = 1, q, temp;
    while (r1 != 0) {
        q = r0 / r1;
        temp = r0 - q * r1;
        r0 = r1;
        r1 = temp;
        temp = t0 - q * t1;
        t0 = t1;
        t1 = temp;
    }
    if (r0 != 1)
        return -1;
    return t0 < 0 ? t0 + m : t0;
}

int encrypt(int m, rsa_key key) {
    return modpow(m, key.e, key.n);
}

int decrypt(int c, rsa_key key) {
    return modpow(c, key.d, key.n);
}

int modpow(int base, int exponent, int modulus) {
    int result = 1;
    while (exponent > 0) {
        if (exponent & 1)
            result = (result * base) % modulus;
        exponent >>= 1;
        base = (base * base) % modulus;
    }
    return result;
}

int main() {
    int p = 7;
    int q = 11;
    rsa_key keys = generate_keys(p, q);

    int message = 123;
    int encrypted = encrypt(message, keys);
    int decrypted = decrypt(encrypted, keys);

    printf("Original message: %d\n", message);
    printf("Encrypted message: %d\n", encrypted);
    printf("Decrypted message: %d\n", decrypted);

    return 0;
}