//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 256 // AES key size in bits
#define AES_BLOCK_SIZE 16 // AES block size in bytes
#define MAX_INPUT_SIZE 1024

// Function to check the result of an operation and handle errors accordingly
void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to generate a random key
void generate_random_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_SIZE / 8)) {
        handle_error("Error generating random key.");
    }
}

// Function to encrypt plaintext using AES
void aes_encrypt(const unsigned char *plaintext, unsigned char *ciphertext, const unsigned char *key) {
    AES_KEY enc_key;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE, &enc_key) < 0) {
        handle_error("Error setting encrypt key.");
    }

    unsigned char iv[AES_BLOCK_SIZE]; // Initialization vector
    // Ensure the IV is random
    if (!RAND_bytes(iv, AES_BLOCK_SIZE)) {
        handle_error("Error generating random IV.");
    }

    // Prepend IV to ciphertext for use in decryption
    memcpy(ciphertext, iv, AES_BLOCK_SIZE);
    
    // Encrypt the plaintext
    AES_cbc_encrypt(plaintext, ciphertext + AES_BLOCK_SIZE, (unsigned long)strlen((const char *)plaintext), &enc_key, iv, AES_ENCRYPT);
}

// Function to decrypt ciphertext using AES
void aes_decrypt(const unsigned char *ciphertext, unsigned char *plaintext, const unsigned char *key) {
    AES_KEY dec_key;
    if (AES_set_decrypt_key(key, AES_KEY_SIZE, &dec_key) < 0) {
        handle_error("Error setting decrypt key.");
    }

    unsigned char iv[AES_BLOCK_SIZE];
    // Extract the IV from the ciphertext
    memcpy(iv, ciphertext, AES_BLOCK_SIZE);

    // Decrypt the ciphertext
    AES_cbc_encrypt(ciphertext + AES_BLOCK_SIZE, plaintext, (unsigned long)(strlen((char *)ciphertext) - AES_BLOCK_SIZE), &dec_key, iv, AES_DECRYPT);
}

// Function to prompt the user for plaintext input
void prompt_for_input(unsigned char *input) {
    printf("Enter plaintext: ");
    if (fgets((char *)input, MAX_INPUT_SIZE, stdin) == NULL) {
        handle_error("Failed to read input.");
    }
    
    // Remove trailing newline character, if exists
    size_t len = strlen((char *)input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

int main() {
    unsigned char key[AES_KEY_SIZE / 8]; // Buffer for the key
    unsigned char plaintext[MAX_INPUT_SIZE]; // Buffer for the plaintext
    unsigned char ciphertext[MAX_INPUT_SIZE + AES_BLOCK_SIZE]; // Buffer for the ciphertext

    // Generate a random AES key
    generate_random_key(key);

    // Prompt the user for plaintext
    prompt_for_input(plaintext);

    // Encrypt the plaintext
    aes_encrypt(plaintext, ciphertext, key);
    printf("Ciphertext (in hex): ");
    for (size_t i = 0; i < strlen((char *)plaintext) + AES_BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Buffer to hold decrypted text, initialize with zero
    unsigned char decryptedtext[MAX_INPUT_SIZE];
    memset(decryptedtext, 0, sizeof(decryptedtext));

    // Decrypt the ciphertext
    aes_decrypt(ciphertext, decryptedtext, key);

    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}