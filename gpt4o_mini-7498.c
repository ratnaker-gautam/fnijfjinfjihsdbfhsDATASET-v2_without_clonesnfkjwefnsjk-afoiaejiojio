//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to compute modular exponentiation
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

// Function to find modular inverse
long long mod_inverse(long long a, long long m) {
    for (long long x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1; // If there is no modular inverse
}

// Function to generate a random prime number (simplified)
int generate_prime() {
    int num;
    // Random number generation
    srand(time(NULL));
    while (1) {
        num = rand() % 100 + 50; // Random number between 50 and 150
        int is_prime = 1;

        for (int i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) return num;
    }
}

// Function to generate RSA keys
void generate_keys(long long *n, long long *e, long long *d) {
    int p = generate_prime();
    int q = generate_prime();

    *n = p * q;                    // n = p * q
    int phi = (p - 1) * (q - 1);   // φ(n) = (p-1)(q-1)

    // Choose e
    *e = 3; // Simplified, normally you'd choose a larger value

    // Ensure that e and φ(n) are coprime
    while (gcd(phi, *e) != 1) {
        (*e)++;
    }

    *d = mod_inverse(*e, phi); // Compute d
}

int encrypt(int plaintext, long long e, long long n) {
    return mod_exp(plaintext, e, n);
}

int decrypt(int ciphertext, long long d, long long n) {
    return mod_exp(ciphertext, d, n);
}

int main() {
    long long n, e, d;

    printf("🚀 Welcome to the RSA Public-Key Crypto System! 🚀\n");

    generate_keys(&n, &e, &d);

    printf("✨ Generated keys: \n");
    printf("Public Key (n, e): (%lld, %lld)\n", n, e);
    printf("Private Key (d): %lld\n\n", d);
    
    // Example plaintext
    int plaintext;
    printf("Enter a plaintext integer (0-100): ");
    scanf("%d", &plaintext);

    if (plaintext < 0 || plaintext > 100) {
        printf("❌ Please enter a number between 0 and 100!\n");
        return 1;
    }

    printf("Encrypting message %d...\n", plaintext);
    int ciphertext = encrypt(plaintext, e, n);
    printf("✨ Encrypted ciphertext: %d\n", ciphertext);

    printf("Decrypting message...\n");
    int decrypted = decrypt(ciphertext, d, n);
    printf("✨ Decrypted plaintext: %d\n", decrypted);

    if (plaintext == decrypted) {
        printf("Success! The decrypted message matches the original!\n");
    } else {
        printf("❌ Something went wrong in decryption...\n");
    }

    return 0;
}