//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to calculate GCD
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to calculate modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to find a prime number to use as a key
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// Function to generate a random prime number
int generate_prime(int lower, int upper) {
    int num;
    do {
        num = (rand() % (upper - lower + 1)) + lower;
    } while (!is_prime(num));
    return num;
}

// Generate public and private keys
void generate_keys(int *e, int *d, int *n) {
    // Generate two large prime numbers p and q
    int p = generate_prime(61, 67); // Change range for bigger primes
    int q = generate_prime(71, 79);

    *n = p * q; // n = pq
    int phi = (p - 1) * (q - 1); // phi(n)

    // Choose e such that e is relatively prime to phi
    do {
        *e = rand() % (phi - 1) + 1; // e is between 1 and phi-1
    } while (gcd(*e, phi) != 1); // Ensure e and phi are coprime

    // Calculate d such that d * e ≡ 1 (mod phi)
    // Using Extended Euclidean Algorithm to find d
    for (*d = 1; (*d * *e) % phi != 1; (*d)++);
}

// Encrypt the message using the public key (e, n)
long long encrypt(long long msg, int e, int n) {
    return mod_exp(msg, e, n);
}

// Decrypt the ciphertext using the private key (d, n)
long long decrypt(long long cipher, int d, int n) {
    return mod_exp(cipher, d, n);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    long long message;
    printf("Enter a number to encrypt: ");
    scanf("%lld", &message);

    long long encrypted_msg = encrypt(message, e, n);
    printf("Encrypted Message: %lld\n", encrypted_msg);

    long long decrypted_msg = decrypt(encrypted_msg, d, n);
    printf("Decrypted Message: %lld\n", decrypted_msg);

    return 0;
}