//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 128 // AES 128-bit key
#define AES_BLOCK_SIZE 16   // AES block size (16 bytes)
#define BUFFER_SIZE 1024    // Input buffer size

void handleErrors() {
    ERR_print_errors_fp(stderr);
    abort();
}

void generate_random_key(unsigned char *key, int key_length) {
    if (!RAND_bytes(key, key_length)) {
        handleErrors();
    }
}

void encrypt(unsigned char *key, unsigned char *input, unsigned char *output) {
    AES_KEY enc_key;
    AES_set_encrypt_key(key, AES_KEY_LENGTH, &enc_key);
    AES_encrypt(input, output, &enc_key);
}

void decrypt(unsigned char *key, unsigned char *input, unsigned char *output) {
    AES_KEY dec_key;
    AES_set_decrypt_key(key, AES_KEY_LENGTH, &dec_key);
    AES_decrypt(input, output, &dec_key);
}

void print_hex(unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8]; // AES key
    unsigned char iv[AES_BLOCK_SIZE];       // Initialization vector
    unsigned char input[BUFFER_SIZE];       // Input buffer
    unsigned char encrypted[AES_BLOCK_SIZE]; // Encrypted output
    unsigned char decrypted[AES_BLOCK_SIZE]; // Decrypted output

    // Generate random key
    generate_random_key(key, sizeof(key));
    printf("Random AES Key: ");
    print_hex(key, sizeof(key));

    // Get input message from user
    printf("Enter a message of exactly 16 bytes: ");
    fgets((char *)input, BUFFER_SIZE, stdin);
    input[strcspn((char *)input, "\n")] = 0; // Remove newline character

    if (strlen((char *)input) != AES_BLOCK_SIZE) {
        fprintf(stderr, "Input message must be exactly 16 bytes!\n");
        return 1;
    }

    // Encrypt the input message
    encrypt(key, input, encrypted);
    printf("Encrypted message (hex): ");
    print_hex(encrypted, AES_BLOCK_SIZE);

    // Decrypt the message back
    decrypt(key, encrypted, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    return 0;
}