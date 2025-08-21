//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 256

// Function prototypes
void generate_keys(int *e, int *d, int *n);
int gcd(int a, int b);
int mod_inverse(int a, int m);
void encrypt(char *message, int e, int n, char *encrypted);
void decrypt(char *encrypted, int d, int n, char *decrypted);
int mod_exp(int base, int exp, int mod);

int main() {
    int e, d, n;
    char message[MAX_SIZE], encrypted[MAX_SIZE], decrypted[MAX_SIZE];

    // Generate RSA keys
    generate_keys(&e, &d, &n);
    printf("Public Key: (e = %d, n = %d)\n", e, n);
    printf("Private Key: (d = %d, n = %d)\n", d, n);

    // Input message
    printf("Enter a message (max 255 characters): ");
    fgets(message, MAX_SIZE, stdin);
    message[strcspn(message, "\n")] = 0; // Remove trailing newline

    // Encrypt the message
    encrypt(message, e, n, encrypted);
    printf("Encrypted Message: %s\n", encrypted);

    // Decrypt the message
    decrypt(encrypted, d, n, decrypted);
    printf("Decrypted Message: %s\n", decrypted);

    return 0;
}

// Function to generate RSA keys (simplified, not secure)
void generate_keys(int *e, int *d, int *n) {
    int p = 61; // Prime number
    int q = 53; // Prime number
    *n = p * q; // n = p * q
    int phi = (p - 1) * (q - 1); // phi(n)

    // Choose e
    *e = 17; // Commonly used value for e
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d (modular inverse of e)
    *d = mod_inverse(*e, phi);
}

// Function to compute gcd
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute modular inverse using Extended Euclidean Algorithm
int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;

    if (m == 1)
        return 0;

    while (a > 1) {
        // q is quotient
        q = a / m;
        t = m;
        // m is remainder now, process same as Euclid's algorithm
        m = a % m;
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }

    // Make x1 positive
    if (x1 < 0)
        x1 += m0;

    return x1;
}

// Function to encrypt the message
void encrypt(char *message, int e, int n, char *encrypted) {
    int len = strlen(message);
    for (int i = 0; i < len; i++) {
        int m = (int)message[i];
        int c = mod_exp(m, e, n);
        sprintf(encrypted + (i * 4), "%03d", c); // Store as 3-digit integers
    }
}

// Function to decrypt the message
void decrypt(char *encrypted, int d, int n, char *decrypted) {
    int len = strlen(encrypted) / 3;
    for (int i = 0; i < len; i++) {
        char buffer[4];
        strncpy(buffer, encrypted + (i * 3), 3);
        buffer[3] = '\0';
        int c = atoi(buffer);
        int m = mod_exp(c, d, n);
        decrypted[i] = (char)m;
    }
    decrypted[len] = '\0';
}

// Function to perform modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // exp /= 2
        base = (base * base) % mod;
    }
    return result;
}