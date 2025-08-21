//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(1);
}

void aes_encrypt(const unsigned char *input, unsigned char *output, const unsigned char *key) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) handleErrors();
    AES_encrypt(input, output, &encryptKey);
}

void aes_decrypt(const unsigned char *input, unsigned char *output, const unsigned char *key) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) handleErrors();
    AES_decrypt(input, output, &decryptKey);
}

void generate_random_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_BLOCK_SIZE)) handleErrors();
}

int main() {
    // Key and input setup
    unsigned char key[AES_BLOCK_SIZE];
    generate_random_key(key);
    
    unsigned char input[AES_BLOCK_SIZE];
    unsigned char output[AES_BLOCK_SIZE];
    unsigned char decryptedtext[AES_BLOCK_SIZE];

    printf("Enter a 16-byte string to encrypt: ");
    if (fgets((char *)input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(1);
    }

    // Ensure input is exactly 16 bytes
    if (strlen((char *)input) < 16) {
        fprintf(stderr, "Input must be 16 bytes (use padding if necessary).\n");
        exit(1);
    }
    
    // Padding input if necessary - adding '\0' for safety
    if (strlen((char *)input) < AES_BLOCK_SIZE) {
        input[strlen((char *)input) - 1] = '\0'; // Replace newline
        for (size_t i = strlen((char *)input); i < AES_BLOCK_SIZE; ++i) {
            input[i] = '\0'; // Zero padding
        }
    }

    // Encrypting
    aes_encrypt(input, output, key);
    printf("Encrypted text: ");
    for (int i = 0; i < AES_BLOCK_SIZE; ++i) {
        printf("%x ", output[i]);
    }
    printf("\n");

    // Decrypting back
    aes_decrypt(output, decryptedtext, key);
    printf("Decrypted text: ");
    for (int i = 0; i < AES_BLOCK_SIZE; ++i) {
        printf("%c", decryptedtext[i]);
    }
    printf("\n");

    return 0;
}