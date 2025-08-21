//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

unsigned long generate_prime(int lower, int upper) {
    unsigned long prime;
    int is_prime;
    srand(time(0));
    while (1) {
        prime = (rand() % (upper - lower + 1)) + lower;
        if (prime <= 1) continue;
        is_prime = 1;
        for (int i = 2; i <= sqrt(prime); i++) {
            if (prime % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) break;
    }
    return prime;
}

unsigned long gcd(unsigned long a, unsigned long b) {
    while (b) {
        unsigned long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

unsigned long mod_inverse(unsigned long e, unsigned long phi) {
    unsigned long m0 = phi, t, q;
    unsigned long x0 = 0, x1 = 1;
    if (phi == 1) return 0;
    while (e > 1) {
        q = e / phi;
        t = phi;
        phi = e % phi; e = t;
        t = x0;
        x0 = x1 - q * x0; x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}

void generate_keys(unsigned long *n, unsigned long *e, unsigned long *d) {
    unsigned long p = generate_prime(100, 200);
    unsigned long q = generate_prime(100, 200);    
    *n = p * q;
    unsigned long phi = (p - 1) * (q - 1);
    
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    *d = mod_inverse(*e, phi);
}

unsigned long encrypt(unsigned long plaintext, unsigned long e, unsigned long n) {
    unsigned long ciphertext = 1;
    for (unsigned long i = 0; i < e; i++) {
        ciphertext = (ciphertext * plaintext) % n;
    }
    return ciphertext;
}

unsigned long decrypt(unsigned long ciphertext, unsigned long d, unsigned long n) {
    unsigned long plaintext = 1;
    for (unsigned long i = 0; i < d; i++) {
        plaintext = (plaintext * ciphertext) % n;
    }
    return plaintext;
}

int main() {
    unsigned long n, e, d;
    generate_keys(&n, &e, &d);
    
    printf("Public Key: (e: %lu, n: %lu)\n", e, n);
    printf("Private Key: (d: %lu, n: %lu)\n", d, n);

    unsigned long message;
    printf("Enter a number to encrypt (less than %lu): ", n);
    scanf("%lu", &message);
    
    if (message >= n) {
        printf("Message must be less than %lu\n", n);
        return 1;
    }

    unsigned long encrypted = encrypt(message, e, n);
    printf("Encrypted message: %lu\n", encrypted);
    
    unsigned long decrypted = decrypt(encrypted, d, n);
    printf("Decrypted message: %lu\n", decrypted);

    return 0;
}