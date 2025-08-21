//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// AES key length in bytes
#define AES_KEY_LENGTH 16 // 128 bits

void handleErrors(void) {
    fprintf(stderr, "An error occurred during the operation.\n");
    exit(EXIT_FAILURE);
}

// AES encryption function
void aes_encrypt(const uint8_t *input, const uint8_t *key, uint8_t *output) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH * 8, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(input, output, &encryptKey);
}

// AES decryption function
void aes_decrypt(const uint8_t *input, const uint8_t *key, uint8_t *output) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH * 8, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(input, output, &decryptKey);
}

void generate_key(uint8_t *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH)) {
        handleErrors();
    }
}

void print_hex(const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    const char *plaintext = "Hello, this is a test message!";
    uint8_t key[AES_KEY_LENGTH];
    uint8_t ciphertext[AES_BLOCK_SIZE]; // AES_BLOCK_SIZE is 16 bytes
    uint8_t decryptedtext[AES_BLOCK_SIZE];

    // Generate AES key
    generate_key(key);
    printf("AES Key: ");
    print_hex(key, sizeof(key));

    // Ensure plaintext size is less than or equal to block size
    if (strlen(plaintext) > AES_BLOCK_SIZE) {
        fprintf(stderr, "Plaintext size exceeds block size.\n");
        return EXIT_FAILURE;
    }

    // Create a block for plaintext
    uint8_t padded_plaintext[AES_BLOCK_SIZE] = {0};
    memcpy(padded_plaintext, plaintext, strlen(plaintext));

    // Encrypt the plaintext
    printf("Plaintext: %s\n", padded_plaintext);
    aes_encrypt(padded_plaintext, key, ciphertext);
    printf("Ciphertext: ");
    print_hex(ciphertext, sizeof(ciphertext));

    // Decrypt the ciphertext
    aes_decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted text: ");
    print_hex(decryptedtext, sizeof(decryptedtext));

    // Print the decrypted message as string
    printf("Decrypted message: %s\n", decryptedtext);

    return EXIT_SUCCESS;
}