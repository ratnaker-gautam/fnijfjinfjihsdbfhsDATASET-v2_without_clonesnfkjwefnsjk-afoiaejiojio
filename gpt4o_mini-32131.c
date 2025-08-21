//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

unsigned long gcd(unsigned long a, unsigned long b);
unsigned long mod_inverse(unsigned long a, unsigned long m);
unsigned long power_mod(unsigned long base, unsigned long exp, unsigned long mod);
void generate_keys(unsigned long *e, unsigned long *d, unsigned long *n, unsigned long p, unsigned long q);
unsigned long encrypt(unsigned long e, unsigned long n, unsigned long message);
unsigned long decrypt(unsigned long d, unsigned long n, unsigned long cipher);
unsigned long is_prime(unsigned long num);

int main() {
    unsigned long p = 61; // You can replace these numbers with large random primes
    unsigned long q = 53; // To enhance security in a real scenario
    unsigned long e, d, n;

    // Generate RSA keys
    generate_keys(&e, &d, &n, p, q);
    printf("Public Key: (e: %lu, n: %lu)\n", e, n);
    printf("Private Key: (d: %lu, n: %lu)\n", d, n);

    // Encrypt a message
    unsigned long message = 65; // This is the message to be encrypted
    unsigned long cipher = encrypt(e, n, message);
    printf("Encrypted Message: %lu\n", cipher);

    // Decrypt the message
    unsigned long decrypted_message = decrypt(d, n, cipher);
    printf("Decrypted Message: %lu\n", decrypted_message);

    return 0;
}

unsigned long gcd(unsigned long a, unsigned long b) {
    while (b != 0) {
        unsigned long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

unsigned long mod_inverse(unsigned long a, unsigned long m) {
    a = a % m;
    for (unsigned long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return 0; // Should not reach here if inputs are correct
}

unsigned long power_mod(unsigned long base, unsigned long exp, unsigned long mod) {
    unsigned long result = 1; 
    base = base % mod; 
    while (exp > 0) {
        if (exp % 2 == 1) { // If exp is odd
            result = (result * base) % mod;
        }
        exp = exp >> 1; // exp = exp / 2
        base = (base * base) % mod; 
    }
    return result;
}

void generate_keys(unsigned long *e, unsigned long *d, unsigned long *n, unsigned long p, unsigned long q) {
    *n = p * q;
    unsigned long phi = (p - 1) * (q - 1);

    // Choose e
    *e = 3; // Typically start with the smallest prime
    while (gcd(*e, phi) != 1) {
        *e += 2; // Increment by 2 for odd values
    }
    
    // Calculate d
    *d = mod_inverse(*e, phi);
}

unsigned long encrypt(unsigned long e, unsigned long n, unsigned long message) {
    return power_mod(message, e, n);
}

unsigned long decrypt(unsigned long d, unsigned long n, unsigned long cipher) {
    return power_mod(cipher, d, n);
}

unsigned long is_prime(unsigned long num) {
    if (num <= 1) return 0;
    for (unsigned long i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}