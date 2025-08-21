//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to perform modular exponentiation
long long modular_exponentiation(long long base, long long exponent, long long modulus) {
    long long result = 1;
    base = base % modulus;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * base) % modulus;
        }
        exponent = exponent >> 1; // Divide the exponent by 2
        base = (base * base) % modulus;
    }
    return result;
}

// Generate a simple prime number for keys
int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

void generate_keys(int *e, int *d, int *n) {
    int p = 61;  // This would typically be a random large prime
    int q = 53;  // This would also be a random large prime
    *n = p * q;
    int phi = (p - 1) * (q - 1);
    
    // Choose e
    for (*e = 2; *e < phi; (*e)++) {
        if (gcd(*e, phi) == 1) break;
    }

    // Calculate d
    for (*d = 1; *d < phi; (*d)++) {
        if (((*d) * (*e)) % phi == 1) break;
    }
}

// Function to calculate GCD
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Function to encrypt a message
long long encrypt(int message, int e, int n) {
    return modular_exponentiation(message, e, n);
}

// Function to decrypt a message
long long decrypt(long long cipher, int d, int n) {
    return modular_exponentiation(cipher, d, n);
}

// Main multiplayer communication function
void multiplayer_communication() {
    int e, d, n;
    generate_keys(&e, &d, &n);

    printf("Public Key: (e: %d, n: %d)\n", e, n);
    printf("Private Key: (d: %d, n: %d)\n", d, n);

    // Players communicating
    char play_again;
    do {
        int message;
        printf("Enter a message (numeric only) to send: ");
        scanf("%d", &message);

        long long encrypted_message = encrypt(message, e, n);
        printf("Encrypted message: %lld\n", encrypted_message);

        long long decrypted_message = decrypt(encrypted_message, d, n);
        printf("Decrypted message: %lld\n", decrypted_message);

        printf("Do you want to send another message? (y/n): ");
        scanf(" %c", &play_again);
    } while (play_again == 'y');
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Multiplayer Public-Key Algorithm Simulation!\n");
    multiplayer_communication();
    return 0;
}