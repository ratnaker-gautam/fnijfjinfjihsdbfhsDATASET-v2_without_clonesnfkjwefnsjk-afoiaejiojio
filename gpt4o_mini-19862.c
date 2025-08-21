//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

unsigned long long gcd(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
    unsigned long long m0 = m, t, q;
    unsigned long long x0 = 0, x1 = 1;
    
    if (m == 1) return 0;
    
    while (a > 1) {
        q = a / m;
        t = m;

        m = a % m;
        a = t;
        t = x0;

        x0 = x1 - q * x0;
        x1 = t;
    }

    if (x1 < 0) x1 += m0;
    
    return x1;
}

unsigned long long power(unsigned long long base, unsigned long long exp, unsigned long long modulus) {
    unsigned long long result = 1;
    base = base % modulus;
    
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % modulus;
        }
        exp = exp >> 1;
        base = (base * base) % modulus;
    }
    return result;
}

int is_prime(unsigned long long n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    
    if (n % 2 == 0 || n % 3 == 0) return 0;
    
    for (unsigned long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    }
    return 1;
}

unsigned long long generate_prime() {
    unsigned long long p;
    do {
        p = rand() % 1000 + 1000; // Generate primes in the range 1000-2000
    } while (!is_prime(p));
    return p;
}

void generate_keys(unsigned long long *public_key, unsigned long long *private_key, unsigned long long *n) {
    srand(time(NULL));
    unsigned long long p = generate_prime();
    unsigned long long q = generate_prime();
    
    *n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    
    *public_key = 3; // Commonly used public exponent
    while (gcd(*public_key, phi) != 1) {
        (*public_key)++;
    }
    
    *private_key = mod_inverse(*public_key, phi);
}

unsigned long long encrypt(unsigned long long plaintext, unsigned long long public_key, unsigned long long n) {
    return power(plaintext, public_key, n);
}

unsigned long long decrypt(unsigned long long ciphertext, unsigned long long private_key, unsigned long long n) {
    return power(ciphertext, private_key, n);
}

int main() {
    unsigned long long public_key, private_key, n;
    
    generate_keys(&public_key, &private_key, &n);
    
    printf("Public Key: %llu\n", public_key);
    printf("Private Key: %llu\n", private_key);
    printf("Modulus (n): %llu\n\n", n);

    unsigned long long plaintext;
    printf("Enter number to encrypt (0-9999): ");
    scanf("%llu", &plaintext);
    
    unsigned long long ciphertext = encrypt(plaintext, public_key, n);
    printf("Encrypted: %llu\n", ciphertext);
    
    unsigned long long decrypted = decrypt(ciphertext, private_key, n);
    printf("Decrypted: %llu\n", decrypted);
    
    return 0;
}