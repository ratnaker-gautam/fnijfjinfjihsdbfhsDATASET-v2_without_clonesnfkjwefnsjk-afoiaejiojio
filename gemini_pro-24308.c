//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16

// Simple XOR encryption
void encrypt(unsigned char *plaintext, unsigned char *ciphertext, unsigned char *key, int length) {
    for (int i = 0; i < length; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

// Simple XOR decryption
void decrypt(unsigned char *ciphertext, unsigned char *plaintext, unsigned char *key, int length) {
    for (int i = 0; i < length; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }
}

// Generate a random key
void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

int main() {
    // Generate a random key
    unsigned char key[KEY_SIZE];
    generate_key(key);

    // Define plaintext and ciphertext buffers
    unsigned char plaintext[] = "This is a secret message.";
    int length = strlen(plaintext);
    unsigned char ciphertext[length];

    // Encrypt the plaintext
    encrypt(plaintext, ciphertext, key, length);

    // Print the ciphertext
    printf("Ciphertext: ");
    for (int i = 0; i < length; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext
    decrypt(ciphertext, plaintext, key, length);

    // Print the decrypted plaintext
    printf("Plaintext: %s\n", plaintext);

    return 0;
}