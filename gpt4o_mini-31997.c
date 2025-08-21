//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// Function to encrypt plaintext using AES
void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    AES_set_encrypt_key(key, 128, &encryptKey);
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// Function to decrypt ciphertext using AES
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY decryptKey;
    AES_set_decrypt_key(key, 128, &decryptKey);
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

// Function to print byte data in hex format
void printHex(const char* label, unsigned char* data, int length) {
    printf("%s: ", label);
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    // Warning! Magic number ahead!
    unsigned char key[16]; // Key length for AES-128
    unsigned char plaintext[16] = "SecretMessage!!"; // Your 16-byte plaintext
    unsigned char ciphertext[16];
    unsigned char decryptedtext[16];

    // Filling the AES key with random data
    if (!RAND_bytes(key, sizeof(key))) {
        fprintf(stderr, "Error generating random bytes for key.\n");
        return EXIT_FAILURE;
    }

    printf("Generated Key: \n");
    printHex("Key", key, sizeof(key));

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);
    printHex("Ciphertext", ciphertext, sizeof(ciphertext));

    // Decrypt the ciphertext
    decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted text: %s\n", decryptedtext);

    // Check if decryption was successful
    if (strncmp((const char*)plaintext, (const char*)decryptedtext, sizeof(plaintext)) == 0) {
        printf("Decryption successful! The original message matches the decrypted message.\n");
    } else {
        printf("Decryption failed! The decrypted message does not match the original.\n");
    }

    return EXIT_SUCCESS;
}