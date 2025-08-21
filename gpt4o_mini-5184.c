//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Generate a random prime number with basic sensitivity.
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int generate_prime(int lower, int upper) {
    int prime;
    while (1) {
        prime = rand() % (upper - lower) + lower;
        if (is_prime(prime)) {
            return prime;
        }
    }
}

// Calculate the GCD of two numbers.
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Modular exponentiation
int mod_exp(int base, int exp, int mod) {
    int result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Generate public and private keys
void generate_keys(int *public_key, int *private_key, int *n) {
    int p = generate_prime(100, 200);
    int q = generate_prime(200, 300);

    *n = p * q;
    int phi = (p - 1) * (q - 1);

    // Choose e
    int e;
    for (e = 2; e < phi; e++) {
        if (gcd(e, phi) == 1) break;
    }

    // Calculate d
    int d = 0;
    for (int i = 1; i < phi; i++) {
        if ((e * i) % phi == 1) {
            d = i;
            break;
        }
    }

    *public_key = e;
    *private_key = d;
}

// Encrypt message
int encrypt(int message, int e, int n) {
    return mod_exp(message, e, n);
}

// Decrypt message
int decrypt(int encrypted_message, int d, int n) {
    return mod_exp(encrypted_message, d, n);
}

int main() {
    srand(time(NULL));

    int public_key, private_key, n;
    generate_keys(&public_key, &private_key, &n);

    printf("Public Key: (e: %d, n: %d)\n", public_key, n);
    printf("Private Key: d: %d\n", private_key);

    // Let’s get to the fun part - Encryption humor!
    char message[100];
    printf("What do you want me to encrypt? Speak now, or forever hold your peace! (type with wit): ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    // Let's pretend our message translates to ASCII values for each character
    int encrypted_message;
    for (int i = 0; i < strlen(message); i++) {
        // Rude awakening!
        int ascii_value = (int)message[i];
        printf("Encrypting... Character '%c' with ASCII %d... ", message[i], ascii_value);
        encrypted_message = encrypt(ascii_value, public_key, n);
        printf("Done! Encrypted value: %d\n", encrypted_message);
        printf("Watch out! The encrypted value is more mysterious than a cat in a tuxedo!\n");
    }

    // Sending a message to the recipient!
    printf("Now, let's decrypt the secret code like ninjas!\n");
    int decrypted_message;
    for (int i = 0; i < strlen(message); i++) {
        int ascii_value = (int)message[i];
        // Decrypting encrypted values (which is a mystery, remember?)
        decrypted_message = decrypt(encrypt(ascii_value, public_key, n), private_key, n);
        printf("Decrypting... the mysterious number %d yields us back, the character: '%c'\n", encrypted_message, (char)decrypted_message);
    }

    printf("Operation complete! You just sent a message encrypted tighter than the secrets of a squirrel's stash!\n");

    return 0;
}