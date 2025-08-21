//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: brave
#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16

void handleErrors(void) {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

// Generate a random key
void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_BLOCK_SIZE)) {
        handleErrors();
    }
}

// Encrypt the plaintext using AES
void aes_encrypt(const unsigned char *key, const unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// Decrypt the ciphertext using AES
void aes_decrypt(const unsigned char *key, const unsigned char *ciphertext, unsigned char *decryptedtext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, decryptedtext, &decryptKey);
}

void print_hex(const unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_BLOCK_SIZE];
    unsigned char plaintext[AES_BLOCK_SIZE] = "Hello, World!";
    unsigned char ciphertext[AES_BLOCK_SIZE];
    unsigned char decryptedtext[AES_BLOCK_SIZE];

    printf("Plaintext: %s\n", plaintext);

    // Generate a random key
    generate_key(key);
    printf("Encryption Key: ");
    print_hex(key, AES_BLOCK_SIZE);

    // Perform encryption
    aes_encrypt(key, plaintext, ciphertext);
    printf("Ciphertext: ");
    print_hex(ciphertext, AES_BLOCK_SIZE);

    // Perform decryption
    aes_decrypt(key, ciphertext, decryptedtext);
    decryptedtext[AES_BLOCK_SIZE - 1] = '\0';  // Null terminate the string
    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}