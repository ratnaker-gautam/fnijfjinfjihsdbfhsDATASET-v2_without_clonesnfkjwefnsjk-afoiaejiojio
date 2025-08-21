//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16

void handle_errors() {
    fprintf(stderr, "An error occurred!\n");
    exit(EXIT_FAILURE);
}

void encrypt_message(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY encrypt_key;
    if (AES_set_encrypt_key(key, 128, &encrypt_key) < 0) {
        handle_errors();
    }
    AES_encrypt(plaintext, ciphertext, &encrypt_key);
}

void decrypt_message(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY decrypt_key;
    if (AES_set_decrypt_key(key, 128, &decrypt_key) < 0) {
        handle_errors();
    }
    AES_decrypt(ciphertext, plaintext, &decrypt_key);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_BLOCK_SIZE)) {
        handle_errors();
    }
}

int main() {
    printf("=== Enchanted Forest Encryption Tool ===\n");
    unsigned char key[AES_BLOCK_SIZE];  // Needs to be 128 bits (16 bytes)
    unsigned char plaintext[AES_BLOCK_SIZE];
    unsigned char ciphertext[AES_BLOCK_SIZE];
    unsigned char decryptedtext[AES_BLOCK_SIZE];

    // Generate a random encryption key
    generate_key(key);
    
    // Input a message from the user
    printf("Please enter a message (16 bytes): ");
    if (fgets((char *)plaintext, sizeof(plaintext), stdin) == NULL) {
        handle_errors();
    }

    // Remove newline character from input
    plaintext[strcspn((char *)plaintext, "\n")] = 0;

    // Pad plaintext if less than AES_BLOCK_SIZE
    size_t input_length = strlen((char *)plaintext);
    if (input_length < AES_BLOCK_SIZE) {
        memset(plaintext + input_length, ' ', AES_BLOCK_SIZE - input_length);
    } else if (input_length > AES_BLOCK_SIZE) {
        fprintf(stderr, "Error: Input longer than 16 bytes!\n");
        return EXIT_FAILURE;
    }

    // Encrypt the message
    printf("Encrypting the message...\n");
    encrypt_message(plaintext, key, ciphertext);
    printf("Ciphertext: ");
    for (int i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the message
    printf("Decrypting the message...\n");
    decrypt_message(ciphertext, key, decryptedtext);
    printf("Decrypted text: '%s'\n", decryptedtext);

    return EXIT_SUCCESS;
}