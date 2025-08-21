//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long long gcd(long long a, long long b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

long long mod_inverse(long long e, long long phi) {
    for (long long d = 1; d < phi; d++) {
        if ((e * d) % phi == 1)
            return d;
    }
    return -1; // In case of failure
}

long long power(long long base, long long exp, long long mod) {
    if (exp == 0)
        return 1;
    long long half = power(base, exp / 2, mod);
    if (exp % 2 == 0)
        return (half * half) % mod;
    else
        return (base * half * half) % mod;
}

void generate_keys(long long p, long long q, long long *n, long long *e, long long *d) {
    *n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    // Choose e
    *e = 3; // Starting with small prime number
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }
    
    // Calculate d
    *d = mod_inverse(*e, phi);
}

long long encrypt(long long plaintext, long long e, long long n) {
    return power(plaintext, e, n);
}

long long decrypt(long long ciphertext, long long d, long long n) {
    return power(ciphertext, d, n);
}

void print_keys(long long n, long long e, long long d) {
    printf("Public Key: (n = %lld, e = %lld)\n", n, e);
    printf("Private Key: (n = %lld, d = %lld)\n", n, d);
}

int main() {
    long long p = 61; // Example prime number 1
    long long q = 53; // Example prime number 2
    long long n, e, d;

    generate_keys(p, q, &n, &e, &d);
    print_keys(n, e, d);

    long long plaintext = 65; // Example plaintext
    long long ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted message: %lld\n", ciphertext);

    long long decrypted_text = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decrypted_text);

    return 0;
}