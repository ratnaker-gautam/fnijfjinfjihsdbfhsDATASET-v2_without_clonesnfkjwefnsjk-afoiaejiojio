//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to calculate gcd of two numbers
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to compute modular exponentiation
long long power(int base, int exp, int mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp & 1) 
            result = (result * base) % mod;
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to generate a random prime number (basic implementation)
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

int generate_prime(int start, int end) {
    int prime;
    do {
        prime = rand() % (end - start + 1) + start;
    } while (!is_prime(prime));
    return prime;
}

// Function to generate RSA keys
void generate_keys(int *e, int *d, int *n) {
    int p = generate_prime(100, 999);
    int q = generate_prime(100, 999);
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Select e
    *e = 3; // using a small prime
    while (gcd(*e, phi) != 1) {
        (*e) += 2; // Find next odd number
    }

    // Calculate d
    for (int k = 1; ; k++) {
        if ((1 + k * phi) % *e == 0) {
            *d = (1 + k * phi) / *e;
            break;
        }
    }
}

// Function to encrypt a message
long long encrypt(int e, int n, int message) {
    return power(message, e, n);
}

// Function to decrypt a message
long long decrypt(int d, int n, long long encrypted_message) {
    return power(encrypted_message, d, n);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    int e, d, n;

    // Generate RSA keys
    generate_keys(&e, &d, &n);
    printf("Public Key: (e=%d, n=%d)\n", e, n);
    printf("Private Key: (d=%d)\n", d);

    // Example message to encrypt
    int message;
    printf("Enter a message (0 to 999) to encrypt: ");
    scanf("%d", &message);
    if (message < 0 || message > 999) {
        printf("Message must be between 0 and 999.\n");
        return 1;
    }

    long long encrypted_message = encrypt(e, n, message);
    printf("Encrypted Message: %lld\n", encrypted_message);

    // Decrypt the message
    long long decrypted_message = decrypt(d, n, encrypted_message);
    printf("Decrypted Message: %lld\n", decrypted_message);

    return 0;
}