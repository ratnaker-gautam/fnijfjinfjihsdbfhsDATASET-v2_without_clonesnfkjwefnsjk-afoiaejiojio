//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

long gcd(long a, long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

long mod_inverse(long a, long m) {
    a = a % m;
    for (long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // which means no modular inverse exists
}

long power(long x, long y, long p) {
    long res = 1; // Initialize result
    x = x % p; // Update x if it is more than or equal to p
    while (y > 0) {
        // If y is odd, multiply x with result
        if (y & 1)
            res = (res * x) % p;
        // y must be even now
        y = y >> 1; // y = y/2
        x = (x * x) % p; // Change x to x^2
    }
    return res;
}

void generate_keys(long *e, long *d, long *n) {
    long p = 61; // Replace with a large prime for stronger security
    long q = 53; // Replace with a large prime for stronger security
    *n = p * q; // n is the modulus
    long phi = (p - 1) * (q - 1); // Euler's totient function

    // Choosing e
    *e = 17; // Commonly used prime exponent
    while (gcd(phi, *e) != 1) {
        (*e)++;
    }
    
    // Calculate d
    *d = mod_inverse(*e, phi);
}

long encrypt(long plain_text, long e, long n) {
    return power(plain_text, e, n);
}

long decrypt(long cipher_text, long d, long n) {
    return power(cipher_text, d, n);
}

int main() {
    long e, d, n;
    generate_keys(&e, &d, &n);
    printf("Public Key (e, n): (%ld, %ld)\n", e, n);
    printf("Private Key (d): %ld\n", d);

    long plain_text;
    printf("Enter a number to encrypt (between 0 and %ld): ", n);
    scanf("%ld", &plain_text);
    
    if (plain_text < 0 || plain_text >= n) {
        printf("Invalid input! Please enter a number between 0 and %ld.\n", n);
        return 1;
    }

    long cipher_text = encrypt(plain_text, e, n);
    printf("Encrypted Text: %ld\n", cipher_text);

    long decrypted_text = decrypt(cipher_text, d, n);
    printf("Decrypted Text: %ld\n", decrypted_text);

    return 0;
}