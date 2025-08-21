//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

typedef unsigned long long ull;

// Function to compute gcd of two numbers
ull gcd(ull a, ull b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to compute modular exponentiation
ull mod_exp(ull base, ull exp, ull mod) {
    ull result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // Divide exp by 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to perform the key generation
void generate_keys(ull *n, ull *e, ull *d) {
    ull p = 61, q = 53; // Prime numbers for simplicity
    *n = p * q; // Calculate modulus
    ull phi = (p - 1) * (q - 1); // Calculate phi(n)
    *e = 17; // Choose e (common choice)
    
    // Calculate d using modular inverse
    for (ull k = 1; ; k++) {
        if ((k * phi + 1) % *e == 0) {
            *d = (k * phi + 1) / *e;
            break;
        }
    }
}

// Function to encrypt the message
ull encrypt(ull message, ull e, ull n) {
    return mod_exp(message, e, n);
}

// Function to decrypt the message
ull decrypt(ull cipher_text, ull d, ull n) {
    return mod_exp(cipher_text, d, n);
}

// Function to convert character to ASCII
ull char_to_ascii(char c) {
    return (ull)c;
}

// Function to convert ASCII to character
char ascii_to_char(ull ascii) {
    return (char)ascii;
}

// Function to encrypt a string message
void encrypt_message(const char *message, ull e, ull n) {
    printf("Original Message: %s\n", message);
    printf("Encrypted ASCII Values: ");
    for (size_t i = 0; i < strlen(message); i++) {
        ull encrypted_val = encrypt(char_to_ascii(message[i]), e, n);
        printf("%llu ", encrypted_val);
    }
    printf("\n");
}

// Function to decrypt a string message
void decrypt_message(const ull *cipher_text, size_t length, ull d, ull n) {
    printf("Decrypted Message: ");
    for (size_t i = 0; i < length; i++) {
        char decrypted_char = ascii_to_char(decrypt(cipher_text[i], d, n));
        printf("%c", decrypted_char);
    }
    printf("\n");
}

int main() {
    ull n, e, d;
    generate_keys(&n, &e, &d);
    
    const char *message = "Peaceful RSA";
    ull cipher_text[strlen(message)];
    
    printf("Generating RSA Keys...\n");
    printf("Public Key (n, e): (%llu, %llu)\n", n, e);
    printf("Private Key (d): %llu\n", d);
    
    encrypt_message(message, e, n);
    
    // Encrypt the message into cipher_text
    for (size_t i = 0; i < strlen(message); i++) {
        cipher_text[i] = encrypt(char_to_ascii(message[i]), e, n);
    }
    
    // Now, let's decrypt the message
    decrypt_message(cipher_text, strlen(message), d, n);
    
    return 0;
}