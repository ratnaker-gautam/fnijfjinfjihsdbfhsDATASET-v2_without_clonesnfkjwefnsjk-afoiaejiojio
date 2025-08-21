//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to calculate GCD of two numbers
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to perform modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Function to find a prime number greater than a given number
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Function to generate a random prime number
int generate_prime(int start) {
    int num = start;
    while (!is_prime(num)) {
        num++;
    }
    return num;
}

// Function to generate RSA keys
void generate_keys(int *e, int *d, int *n) {
    int p = generate_prime(50);
    int q = generate_prime(p + 1);
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    // Choose e
    *e = 3; // Commonly used prime for e
    while (gcd(*e, phi) != 1) {
        (*e) += 2;
    }

    // Calculate d
    int k = 1; // multiplier for phi
    while (1) {
        if ((k * phi + 1) % *e == 0) {
            *d = (k * phi + 1) / *e;
            break;
        }
        k++;
    }
}

// Function to encrypt the message
long long encrypt(long long plaintext, int e, int n) {
    return mod_exp(plaintext, e, n);
}

// Function to decrypt the message
long long decrypt(long long ciphertext, int d, int n) {
    return mod_exp(ciphertext, d, n);
}

int main() {
    srand(time(0)); // Seed for random prime generation
    int e, d, n;
    
    // Generate public and private keys
    generate_keys(&e, &d, &n);
    
    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d): %d\n", d);

    long long message;
    printf("Enter a message to encrypt (number): ");
    scanf("%lld", &message);

    // Encryption
    long long ciphertext = encrypt(message, e, n);
    printf("Encrypted message: %lld\n", ciphertext);

    // Decryption
    long long decrypted_message = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    return 0;
}