//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 256
#define AES_BLOCK_SIZE 16
#define MESSAGE_LENGTH 128

void handleErrors() {
    unsigned long err;
    while ((err = ERR_get_error())) {
        fprintf(stderr, "Error: %s\n", ERR_error_string(err, NULL));
    }
    exit(EXIT_FAILURE);
}

void encrypt(unsigned char *plain_text, unsigned char *key, unsigned char *cipher_text) {
    AES_KEY encrypt_key;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encrypt_key) < 0) {
        handleErrors();
    }

    int num_blocks = (strlen((char *)plain_text) + AES_BLOCK_SIZE - 1) / AES_BLOCK_SIZE;
    for (int i = 0; i < num_blocks; i++) {
        AES_encrypt(plain_text + (i * AES_BLOCK_SIZE), cipher_text + (i * AES_BLOCK_SIZE), &encrypt_key);
    }
}

void decrypt(unsigned char *cipher_text, unsigned char *key, unsigned char *plain_text) {
    AES_KEY decrypt_key;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decrypt_key) < 0) {
        handleErrors();
    }

    int num_blocks = strlen((char *)cipher_text) / AES_BLOCK_SIZE;
    for (int i = 0; i < num_blocks; i++) {
        AES_decrypt(cipher_text + (i * AES_BLOCK_SIZE), plain_text + (i * AES_BLOCK_SIZE), &decrypt_key);
    }
    plain_text[num_blocks * AES_BLOCK_SIZE] = '\0'; // Null-terminate the plaintext
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8]; // 256 bit key
    unsigned char plain_text[MESSAGE_LENGTH];
    unsigned char cipher_text[MESSAGE_LENGTH];
    unsigned char decrypted_text[MESSAGE_LENGTH];

    // Generating a secure random key
    generate_key(key);

    // User inputs message
    printf("Enter the plaintext (max 127 chars): ");
    fgets((char *)plain_text, MESSAGE_LENGTH, stdin);
    plain_text[strcspn((char *)plain_text, "\n")] = 0; // Remove newline character

    // Encrypt the plaintext
    encrypt(plain_text, key, cipher_text);
    printf("Cipher Text: ");
    for (int i = 0; i < MESSAGE_LENGTH; i++) {
        printf("%02x", cipher_text[i]);
    }
    printf("\n");

    // Decrypt the cipher_text
    decrypt(cipher_text, key, decrypted_text);
    printf("Decrypted Text: %s\n", decrypted_text);

    return 0;
}