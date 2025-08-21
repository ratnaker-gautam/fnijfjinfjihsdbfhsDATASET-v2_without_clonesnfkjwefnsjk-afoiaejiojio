//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEYLEN 128  // AES key length in bits
#define AES_BLOCK_SIZE 16  // AES block size in bytes

void handleErrors(void) {
    fprintf(stderr, "An error occurred!\n");
    exit(EXIT_FAILURE);
}

// Function to generate a random key
void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEYLEN / 8)) {
        handleErrors();
    }
}

// AES encryption
void aes_encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEYLEN, &encryptKey) != 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// AES decryption
void aes_decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEYLEN, &decryptKey) != 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

// Function to print the hex values of the data
void print_hex(const char *label, unsigned char *data, size_t length) {
    printf("%s: ", label);
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    // Allocate space for key and plaintext
    unsigned char key[AES_KEYLEN / 8]; // AES key
    unsigned char plaintext[AES_BLOCK_SIZE]; // Plaintext block
    unsigned char ciphertext[AES_BLOCK_SIZE]; // Store the encrypted text
    unsigned char decryptedtext[AES_BLOCK_SIZE]; // Store the decrypted text

    // Generate a random AES key
    generate_key(key);
    print_hex("Generated Key", key, sizeof(key));

    // Sample plaintext message (must be AES_BLOCK_SIZE bytes)
    memcpy(plaintext, "Hello, World!!!!", AES_BLOCK_SIZE); // 16 bytes
    print_hex("Plaintext", plaintext, AES_BLOCK_SIZE);

    // Encrypt the plaintext
    aes_encrypt(plaintext, key, ciphertext);
    print_hex("Ciphertext", ciphertext, AES_BLOCK_SIZE);

    // Decrypt the ciphertext
    aes_decrypt(ciphertext, key, decryptedtext);
    print_hex("Decrypted Text", decryptedtext, AES_BLOCK_SIZE);

    // Validate the decryption
    if (memcmp(plaintext, decryptedtext, AES_BLOCK_SIZE) == 0) {
        printf("Decryption successful: The decrypted text matches the original plaintext.\n");
    } else {
        printf("Decryption failed: The decrypted text does not match the original plaintext.\n");
    }

    return 0;
}