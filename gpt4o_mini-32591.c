//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the size of the key used in the encryption and decryption process
#define KEY_SIZE 16

// Function prototypes
void generate_key(unsigned char *key);
void encrypt(const unsigned char *plaintext, unsigned char *ciphertext, const unsigned char *key);
void decrypt(const unsigned char *ciphertext, unsigned char *plaintext, const unsigned char *key);
void print_hex(const unsigned char *data, size_t length);

int main() {
    unsigned char key[KEY_SIZE];
    unsigned char plaintext[128];
    unsigned char ciphertext[128];
    unsigned char decryptedtext[128];

    // Generate a random key for encryption
    generate_key(key);
    printf("Generated Key: ");
    print_hex(key, KEY_SIZE);

    // Sample input message
    strcpy((char *)plaintext, "This is a secret message.");
    printf("Plaintext: %s\n", plaintext);

    // Encrypt the plaintext
    encrypt(plaintext, ciphertext, key);
    printf("Ciphertext: ");
    print_hex(ciphertext, strlen((char *)plaintext));

    // Decrypt the ciphertext
    decrypt(ciphertext, decryptedtext, key);
    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}

// Function to generate a random key
void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256; // Generate random byte values
    }
}

// Simple XOR Encryption / Decryption
void encrypt(const unsigned char *plaintext, unsigned char *ciphertext, const unsigned char *key) {
    size_t len = strlen((char *)plaintext);
    for (size_t i = 0; i < len; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE]; // XOR with key
    }
    ciphertext[len] = '\0'; // Null terminate ciphertext
}

void decrypt(const unsigned char *ciphertext, unsigned char *plaintext, const unsigned char *key) {
    size_t len = strlen((char *)ciphertext);
    for (size_t i = 0; i < len; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE]; // XOR with key
    }
    plaintext[len] = '\0'; // Null terminate plaintext
}

// Function to print data in hexadecimal format
void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}