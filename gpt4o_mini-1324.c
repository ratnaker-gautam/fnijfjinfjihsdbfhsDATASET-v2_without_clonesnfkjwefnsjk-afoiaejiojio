//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16

// Function declarations
void handleErrors(void);
void aes_encrypt(const unsigned char *key, const unsigned char *plaintext, unsigned char *ciphertext);
void aes_decrypt(const unsigned char *key, const unsigned char *ciphertext, unsigned char *plaintext);
void generate_key(unsigned char *key);
void print_hex(const char *msg, const unsigned char *buf, size_t len);

int main() {
    unsigned char key[AES_BLOCK_SIZE];                // AES key
    unsigned char iv[AES_BLOCK_SIZE];                 // Initialization vector
    unsigned char plaintext[AES_BLOCK_SIZE];           // Data to be encrypted
    unsigned char ciphertext[AES_BLOCK_SIZE];          // Encrypted data
    unsigned char decryptedtext[AES_BLOCK_SIZE];       // Decrypted data

    // Generate a random AES key
    generate_key(key);
    printf("Generated AES Key:\n");
    print_hex("", key, sizeof(key));

    // Generate a random initialization vector
    if (!RAND_bytes(iv, sizeof(iv))) {
        handleErrors();
    }

    // Prompt user for plaintext
    printf("Enter the plaintext (16 bytes): ");
    fgets((char *)plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn((char *)plaintext, "\n")] = 0;  // Remove newline

    // Ensure the plaintext is exactly 16 bytes long
    if (strlen((char *)plaintext) != AES_BLOCK_SIZE) {
        fprintf(stderr, "Error: Plaintext must be exactly 16 bytes.\n");
        return EXIT_FAILURE;
    }

    // AES encryption
    aes_encrypt(key, plaintext, ciphertext);
    printf("Ciphertext:\n");
    print_hex("", ciphertext, sizeof(ciphertext));

    // AES decryption
    aes_decrypt(key, ciphertext, decryptedtext);
    printf("Decrypted Text:\n");
    printf("%s\n", decryptedtext);

    return EXIT_SUCCESS;
}

void handleErrors(void) {
    fprintf(stderr, "An error occurred. Exiting.\n");
    exit(EXIT_FAILURE);
}

void aes_encrypt(const unsigned char *key, const unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

void aes_decrypt(const unsigned char *key, const unsigned char *ciphertext, unsigned char *plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_BLOCK_SIZE)) {
        handleErrors();
    }
}

void print_hex(const char *msg, const unsigned char *buf, size_t len) {
    if (msg && msg[0]) printf("%s", msg);
    for (size_t i = 0; i < len; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}