//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to perform the extended Euclidean algorithm
int gcd_extended(int a, int b, int *x, int *y) {
    if (a == 0) {
        *x = 0;
        *y = 1;
        return b;
    }
    int x1, y1;
    int gcd = gcd_extended(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;
    return gcd;
}

// Function to perform modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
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

// Function to generate random prime number (using simple method for the sake of example)
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generate_prime() {
    int num;
    while (1) {
        num = rand() % 100 + 1;
        if (is_prime(num)) return num;
    }
}

// Function to generate keys
void generate_keys(int *e, int *d, int *n) {
    int p = generate_prime();
    int q = generate_prime();
    *n = p * q;
    int phi = (p - 1) * (q - 1);

    *e = 3; // A common choice for e

    // Ensure e is coprime to phi
    int x, y;
    while (gcd_extended(*e, phi, &x, &y) != 1) {
        (*e)++;
    }

    // Calculate d
    *d = (x % phi + phi) % phi;
}

// Function to encrypt a message
long long encrypt(int e, int n, long long message) {
    return mod_exp(message, e, n);
}

// Function to decrypt a message
long long decrypt(int d, int n, long long cipher) {
    return mod_exp(cipher, d, n);
}

int main() {
    srand(time(NULL));
    
    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e = %d, n = %d)\n", e, n);
    printf("Private Key: (d = %d)\n", d);

    char message[50];
    printf("Enter a message (number between 0 and 100): ");
    fgets(message, sizeof(message), stdin);
    long long msg = atoll(message);

    if (msg < 0 || msg > 100) {
        printf("Message must be between 0 and 100.\n");
        return 1;
    }

    // Encrypt
    long long cipher = encrypt(e, n, msg);
    printf("Encrypted Message: %lld\n", cipher);

    // Decrypt
    long long decrypted_msg = decrypt(d, n, cipher);
    printf("Decrypted Message: %lld\n", decrypted_msg);

    return 0;
}