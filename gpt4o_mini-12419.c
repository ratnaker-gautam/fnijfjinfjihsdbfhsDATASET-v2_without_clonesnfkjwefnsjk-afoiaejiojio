//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to calculate the GCD
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to perform modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Generate a prime number using trial division
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// Generate random prime numbers p and q
void generate_keys(int *p, int *q) {
    srand(time(NULL));
    *p = rand() % 100 + 50; // Random prime between 50 and 150
    while (!is_prime(*p)) {
        (*p)++;
    }
    *q = rand() % 100 + 50; // Random prime between 50 and 150
    while (!is_prime(*q) || *q == *p) {
        (*q)++;
    }
}

// Calculate the public and private keys
void calculate_keys(int p, int q, int *e, int *d, int *n) {
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    *e = 2;
    while (gcd(phi, *e) != 1) {
        (*e)++;
    }

    // Finding d, the mod inverse of e
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// Function to encrypt the message
long long encrypt(long long message, int e, int n) {
    return mod_pow(message, e, n);
}

// Function to decrypt the ciphertext
long long decrypt(long long ciphertext, int d, int n) {
    return mod_pow(ciphertext, d, n);
}

int main() {
    int p, q, n, e, d;
    generate_keys(&p, &q);
    calculate_keys(p, q, &e, &d, &n);

    printf("Generated primes: p = %d, q = %d\n", p, q);
    printf("Public Key (e, n): (%d, %d)\n", e, n);
    printf("Private Key (d): %d\n", d);
    
    long long message;
    printf("Enter a message to encrypt (numerical value): ");
    scanf("%lld", &message);

    long long ciphertext = encrypt(message, e, n);
    printf("Encrypted message (ciphertext): %lld\n", ciphertext);

    long long decrypted_message = decrypt(ciphertext, d, n);
    printf("Decrypted message: %lld\n", decrypted_message);

    if (message == decrypted_message) {
        printf("Success! The decrypted message matches the original.\n");
    } else {
        printf("Error! The decrypted message does not match the original.\n");
    }

    return 0;
}