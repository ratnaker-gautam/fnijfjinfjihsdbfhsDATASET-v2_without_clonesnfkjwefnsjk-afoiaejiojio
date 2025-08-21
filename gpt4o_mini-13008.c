//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 128 // AES-128
#define BLOCK_SIZE 16      // AES block size in bytes

// Function prototypes
void handleErrors(void);
void generate_key(unsigned char *key);
void encrypt(unsigned char *plaintext, unsigned char *ciphertext, unsigned char *key);
void decrypt(unsigned char *ciphertext, unsigned char *plaintext, unsigned char *key);
void print_hex(const char *label, unsigned char *data, size_t length);

int main() {
    unsigned char key[AES_KEY_LENGTH / 8];
    unsigned char plaintext[BLOCK_SIZE] = "Hello, World!";
    unsigned char ciphertext[BLOCK_SIZE];
    unsigned char decryptedtext[BLOCK_SIZE];

    // Generate random AES key
    generate_key(key);
    printf("AES Key: ");
    print_hex("", key, sizeof(key));

    // Encrypt plaintext
    encrypt(plaintext, ciphertext, key);
    printf("Ciphertext: ");
    print_hex("", ciphertext, sizeof(ciphertext));

    // Decrypt ciphertext
    decrypt(ciphertext, decryptedtext, key);
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}

void handleErrors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

void encrypt(unsigned char *plaintext, unsigned char *ciphertext, unsigned char *key) {
    AES_KEY enc_key;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &enc_key) < 0) {
        fprintf(stderr, "Failed to set encryption key\n");
        exit(EXIT_FAILURE);
    }
    AES_encrypt(plaintext, ciphertext, &enc_key);
}

void decrypt(unsigned char *ciphertext, unsigned char *plaintext, unsigned char *key) {
    AES_KEY dec_key;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &dec_key) < 0) {
        fprintf(stderr, "Failed to set decryption key\n");
        exit(EXIT_FAILURE);
    }
    AES_decrypt(ciphertext, plaintext, &dec_key);
}

void print_hex(const char *label, unsigned char *data, size_t length) {
    if (label) {
        printf("%s", label);
    }
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}