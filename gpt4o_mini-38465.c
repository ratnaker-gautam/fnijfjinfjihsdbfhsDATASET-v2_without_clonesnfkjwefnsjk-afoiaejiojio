//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
long long gcd(long long a, long long b);
long long mod_inverse(long long a, long long m);
long long modular_exponentiation(long long base, long long exp, long long mod);
long long generate_prime();
void generate_keypair(long long *public_key, long long *private_key);
long long encrypt(long long plaintext, long long e, long long n);
long long decrypt(long long ciphertext, long long d, long long n);

// GCD - Greatest Common Divisor
long long gcd(long long a, long long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

// Modular Inverse
long long mod_inverse(long long a, long long m) {
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Modular inverse does not exist
}

// Modular Exponentiation
long long modular_exponentiation(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) { // If exp is odd
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Generate a pseudo-random prime for simplicity
long long generate_prime() {
    int prime_candidates[] = {61, 67}; // Simple fixed primes
    return prime_candidates[rand() % 2];
}

// Generate RSA Key Pair
void generate_keypair(long long *public_key, long long *private_key) {
    long long p = generate_prime();
    long long q = generate_prime();
    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    long long e = 3; // Common choice for e
    while (gcd(e, phi) != 1) {
        e++;
    }
    
    long long d = mod_inverse(e, phi);
    
    *public_key = e;
    *private_key = d;
    
    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d, n): (%lld, %lld)\n", d, n);
}

// Encrypt a message
long long encrypt(long long plaintext, long long e, long long n) {
    return modular_exponentiation(plaintext, e, n);
}

// Decrypt a message
long long decrypt(long long ciphertext, long long d, long long n) {
    return modular_exponentiation(ciphertext, d, n);
}

// The main event of the puzzle
int main() {
    long long public_key, private_key;
    srand(1234); // Seed for reproducibility

    printf("Welcome to the RSA Encryption Puzzle!\n\n");
    generate_keypair(&public_key, &private_key);

    // User input
    long long plaintext;
    printf("Enter a message to encrypt (as a number, e.g., 123): ");
    scanf("%lld", &plaintext);

    long long encrypted = encrypt(plaintext, public_key, public_key);
    printf("Encrypted message: %lld\n", encrypted);

    long long decrypted = decrypt(encrypted, private_key, public_key);
    printf("Decrypted message: %lld\n", decrypted);

    printf("\nThank you for playing in the RSA maze! \n");
    return 0;
}