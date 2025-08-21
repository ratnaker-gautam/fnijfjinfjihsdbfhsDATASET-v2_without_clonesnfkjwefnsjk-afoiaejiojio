//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 256 // AES key length
#define AES_BLOCK_SIZE 16  // AES block size

void handleErrors(void) {
    fprintf(stderr, "An error occurred\n");
    exit(EXIT_FAILURE);
}

void aes_encrypt(unsigned char *key, unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

void aes_decrypt(unsigned char *key, unsigned char *ciphertext, unsigned char *plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

void generate_random_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8]; // AES key
    unsigned char plaintext[AES_BLOCK_SIZE]; // Plaintext
    unsigned char ciphertext[AES_BLOCK_SIZE]; // Ciphertext
    unsigned char decryptedtext[AES_BLOCK_SIZE]; // Decrypted text

    // Generate a random key
    generate_random_key(key);
    printf("Generated AES Key: ");
    for(int i = 0; i < AES_KEY_LENGTH / 8; ++i)
        printf("%02x", key[i]);
    printf("\n");

    // Input plaintext
    printf("Enter a 16-character plaintext: ");
    fgets((char *)plaintext, sizeof(plaintext), stdin);
    // Remove newline character if present
    plaintext[strcspn((char *)plaintext, "\n")] = 0;
    
    // If input is less than 16 characters, pad with spaces
    if (strlen((char *)plaintext) < AES_BLOCK_SIZE) {
        for (size_t i = strlen((char *)plaintext); i < AES_BLOCK_SIZE; ++i)
            plaintext[i] = ' ';
    }

    // Encrypt the plaintext
    aes_encrypt(key, plaintext, ciphertext);

    // Print the ciphertext
    printf("Ciphertext: ");
    for(int i = 0; i < AES_BLOCK_SIZE; ++i)
        printf("%02x", ciphertext[i]);
    printf("\n");

    // Decrypt the ciphertext
    aes_decrypt(key, ciphertext, decryptedtext);

    // Print the decrypted text
    printf("Decrypted text: ");
    for(int i = 0; i < AES_BLOCK_SIZE; ++i)
        printf("%c", decryptedtext[i]);
    printf("\n");

    return 0;
}