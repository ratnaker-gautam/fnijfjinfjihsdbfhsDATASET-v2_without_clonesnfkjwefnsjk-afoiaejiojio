//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_LENGTH 64

// Function prototypes
void generate_key(unsigned char *key);
void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext);
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext);

int main() {
    unsigned char key[KEY_LENGTH];
    unsigned char plaintext[BLOCK_LENGTH];
    unsigned char ciphertext[BLOCK_LENGTH];

    // Generate a random key
    generate_key(key);

    // Get plaintext input from user
    printf("Enter plaintext: ");
    fgets(plaintext, BLOCK_LENGTH, stdin);

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, key, plaintext);

    // Print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}

// Generates a random key of length KEY_LENGTH
void generate_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

// Encrypts the plaintext using the key and stores the result in ciphertext
void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_LENGTH];
    }
}

// Decrypts the ciphertext using the key and stores the result in plaintext
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_LENGTH];
    }
}