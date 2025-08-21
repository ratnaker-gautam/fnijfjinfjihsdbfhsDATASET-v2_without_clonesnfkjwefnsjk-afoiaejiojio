//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to compute gcd
long long gcd(long long a, long long b) {
    if (a == 0)
        return b;
    return gcd(b % a, a);
}

// Function to compute modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate a random prime number
long long random_prime() {
    long long p;
    int is_prime, i;

    while (1) {
        p = rand() % 100 + 50; // Generates a number between 50 and 150
        is_prime = 1;
        for (i = 2; i <= sqrt(p); i++) {
            if (p % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime)
            return p;
    }
}

// Function to generate public and private keys
void generate_keys(long long *n, long long *e, long long *d) {
    long long p = random_prime();
    long long q = random_prime();
    *n = p * q; // n = p * q
    long long phi = (p - 1) * (q - 1); // Euler's totient function

    // Choose e such that 1 < e < phi and gcd(e, phi) == 1
    *e = 3;
    while (gcd(*e, phi) != 1) {
        (*e) += 2; // Increment by 2 to keep e odd
    }

    // Compute d such that (d * e) % phi = 1
    long long k = 1;
    while ((k * phi + 1) % *e != 0) {
        k++;
    }
    *d = (k * phi + 1) / *e;
}

// Function to encrypt a message
long long encrypt(long long plaintext, long long e, long long n) {
    return mod_exp(plaintext, e, n);
}

// Function to decrypt a message
long long decrypt(long long ciphertext, long long d, long long n) {
    return mod_exp(ciphertext, d, n);
}

int main() {
    srand(time(NULL)); // Seed for random prime generation
    long long n, e, d; // Variables for keys
    generate_keys(&n, &e, &d);
    
    printf("Public Key: (e = %lld, n = %lld)\n", e, n);
    printf("Private Key: (d = %lld)\n", d);
    
    long long plaintext, ciphertext, decrypted_text;
    printf("Enter a plaintext number to encrypt (less than %lld): ", n);
    scanf("%lld", &plaintext);
    
    // Ensure plaintext is less than n
    if (plaintext >= n) {
        printf("Plaintext must be less than %lld.\n", n);
        return 1;
    }
    
    ciphertext = encrypt(plaintext, e, n);
    printf("Encrypted Ciphertext: %lld\n", ciphertext);
    
    decrypted_text = decrypt(ciphertext, d, n);
    printf("Decrypted Text: %lld\n", decrypted_text);
    
    if (decrypted_text == plaintext) {
        printf("Decryption successful! The plaintext matches the original input.\n");
    } else {
        printf("Decryption failed! The plaintext does not match the original input.\n");
    }
    
    return 0;
}