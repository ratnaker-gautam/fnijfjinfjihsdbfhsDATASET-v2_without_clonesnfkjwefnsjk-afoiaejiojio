//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRIMES 1000

// Function to calculate greatest common divisor
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to generate a list of prime numbers using the Sieve of Eratosthenes
void sieve_of_eratosthenes(int limit, int* primes, int* prime_count) {
    int is_prime[limit + 1];
    for (int i = 0; i <= limit; i++) {
        is_prime[i] = 1; // Assume all numbers are prime
    }
    
    for (int p = 2; p * p <= limit; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= limit; i += p) {
                is_prime[i] = 0; // Not a prime
            }
        }
    }
    
    *prime_count = 0;
    for (int p = 2; p <= limit; p++) {
        if (is_prime[p]) {
            primes[(*prime_count)++] = p; // Store the prime
        }
    }
}

// Calculate modulo exponentiation
long long mod_exp(long long base, long long exponent, long long modulus) {
    long long result = 1;
    base = base % modulus;

    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        exponent = exponent >> 1;
        base = (base * base) % modulus;
    }
    return result;
}

// Function to generate RSA keys
void generate_rsa_keys(int* e, int* d, long long* n) {
    int primes[MAX_PRIMES];
    int prime_count;
    sieve_of_eratosthenes(1000, primes, &prime_count);
    
    // Select two distinct prime numbers
    int p = primes[rand() % prime_count];
    int q = primes[rand() % prime_count];
    
    while (p == q) {
        q = primes[rand() % prime_count];
    }
    
    // Calculate n and phi(n)
    *n = (long long)p * q;
    long long phi_n = (p - 1) * (q - 1);
    
    // Select an integer e such that 1 < e < phi(n) and gcd(e, phi(n)) = 1
    *e = 3; // Common choice; simple & small, needs checking
    while (gcd(*e, phi_n) != 1) {
        *e += 2; // Increment by 2 to keep it odd
    }
    
    // Compute d, the modular multiplicative inverse of e mod phi(n)
    long long k = 1;
    while (1) {
        long long temp = (k * phi_n + 1);
        if (temp % *e == 0) {
            *d = temp / *e;
            break;
        }
        k++;
    }
}

// Function to encrypt a message
long long rsa_encrypt(long long message, int e, long long n) {
    return mod_exp(message, e, n);
}

// Function to decrypt a message
long long rsa_decrypt(long long encrypted, int d, long long n) {
    return mod_exp(encrypted, d, n);
}

int main() {
    int e, d;
    long long n;

    // Seed random number generator
    srand(time(NULL));

    // Generate RSA keys
    generate_rsa_keys(&e, &d, &n);
    printf("Public Key (e, n): (%d, %lld)\n", e, n);
    printf("Private Key (d): %d\n", d);

    // Example message to encrypt
    long long message = 42; // Peaceful number
    printf("Original Message: %lld\n", message);

    // Encrypt the message
    long long encrypted_message = rsa_encrypt(message, e, n);
    printf("Encrypted Message: %lld\n", encrypted_message);

    // Decrypt the message
    long long decrypted_message = rsa_decrypt(encrypted_message, d, n);
    printf("Decrypted Message: %lld\n", decrypted_message);

    return 0;
}