//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An array of prime numbers we'll use for key generation.
int primes[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47 };
int num_primes = sizeof(primes) / sizeof(int);

// Global variables to store the public key.
int n;
int e;

// Generate a large prime number.
int generate_prime() {
    int p;
    do {
        p = rand();
    } while (!is_prime(p));
    return p;
}

// Check if a number is prime.
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Calculate the Euler totient of a number.
int euler_totient(int n) {
    int phi = n;
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            phi *= (1 - 1.0 / i);
        }
    }
    return phi;
}

// Generate a public key.
void generate_public_key() {
    // Generate two large prime numbers.
    int p = generate_prime();
    int q = generate_prime();

    // Calculate the modulus.
    n = p * q;

    // Calculate the public exponent.
    e = primes[rand() % num_primes];

    // Verify that the public exponent is relatively prime to the Euler totient.
    while (gcd(e, euler_totient(n)) != 1) {
        e = primes[rand() % num_primes];
    }
}

// Calculate the greatest common divisor of two numbers.
int gcd(int a, int b) {
    if (a == 0) {
        return b;
    }
    return gcd(b % a, a);
}

// Encrypt a message using the public key.
int encrypt(int m) {
    return mod_pow(m, e, n);
}

// Decrypt a message using the private key.
int decrypt(int c) {
    // TODO: Implement this function.
    return 0;
}

// Calculate the modular exponentiation of a number.
int mod_pow(int base, int exponent, int modulus) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        base = (base * base) % modulus;
        exponent /= 2;
    }
    return (int)result;
}

// Print the public key.
void print_public_key() {
    printf("Public key: (%d, %d)\n", n, e);
}

// Read a message from the user.
int read_message() {
    char message[100];
    printf("Enter a message to encrypt: ");
    scanf("%s", message);
    return atoi(message);
}

// Main function.
int main() {
    generate_public_key();
    print_public_key();
    int message = read_message();
    int ciphertext = encrypt(message);
    printf("Encrypted message: %d\n", ciphertext);
    // TODO: Decrypt the ciphertext and print the decrypted message.
    return 0;
}