//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
void generate_keys(int *public_key, int *private_key);
int encrypt(int plaintext, int public_key);
int decrypt(int ciphertext, int private_key);
int gcd(int a, int b);
int mod_inverse(int a, int m);

#define MAX_MESSAGE_LENGTH 100

int main() {
    srand(time(NULL)); // Seed the random number generator

    int public_key, private_key;
    generate_keys(&public_key, &private_key);

    printf("Public Key: %d\n", public_key);
    printf("Private Key: %d\n", private_key);

    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message to encrypt (numeric values only): ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Convert message to plaintext
    int plaintext = atoi(message);
    int ciphertext = encrypt(plaintext, public_key);
    printf("Encrypted Message (Ciphertext): %d\n", ciphertext);

    int decrypted_message = decrypt(ciphertext, private_key);
    printf("Decrypted Message (Plaintext): %d\n", decrypted_message);

    return 0;
}

// Function to generate public and private keys
void generate_keys(int *public_key, int *private_key) {
    int p = 61;  // A prime number
    int q = 53;  // Another prime number
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e such that 1 < e < phi and e is coprime to phi
    int e;
    for (e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1) {
            break; // Found e
        }
    }

    *public_key = e; // Public key
    *private_key = mod_inverse(e, phi); // Private key
}

// Function to encrypt a plaintext value
int encrypt(int plaintext, int public_key) {
    // Simple encryption using the formula: ciphertext = (plaintext^public_key) mod n
    return (plaintext * public_key) % (61 * 53); // n = 61 * 53
}

// Function to decrypt a ciphertext value
int decrypt(int ciphertext, int private_key) {
    // Decrypt using the formula: plaintext = (ciphertext^private_key) mod n
    return (ciphertext * private_key) % (61 * 53); // n = 61 * 53
}

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to find modular inverse of a under modulo m
int mod_inverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) {
            return x;
        }
    }
    return -1; // Inverse doesn't exist
}