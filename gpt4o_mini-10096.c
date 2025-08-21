//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 256
#define AES_BLOCK_SIZE 16

void print_hex(const unsigned char *buf, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

void generate_random_key(unsigned char *key, size_t key_length) {
    if (RAND_bytes(key, key_length) != 1) {
        fprintf(stderr, "Error generating random key\n");
        exit(EXIT_FAILURE);
    }
}

void aes_encrypt(const unsigned char *plaintext, unsigned char *ciphertext, const unsigned char *key, const unsigned char *iv) {
    AES_KEY encrypt_key;
    AES_set_encrypt_key(key, AES_KEY_LENGTH, &encrypt_key);
    AES_cbc_encrypt(plaintext, ciphertext, strlen((const char *)plaintext) + 1, &encrypt_key, (unsigned char *)iv, AES_ENCRYPT);
}

void aes_decrypt(const unsigned char *ciphertext, unsigned char *plaintext, const unsigned char *key, const unsigned char *iv) {
    AES_KEY decrypt_key;
    AES_set_decrypt_key(key, AES_KEY_LENGTH, &decrypt_key);
    AES_cbc_encrypt(ciphertext, plaintext, AES_BLOCK_SIZE * ((strlen((const char *)ciphertext) / AES_BLOCK_SIZE) + 1), &decrypt_key, (unsigned char *)iv, AES_DECRYPT);
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8];
    unsigned char iv[AES_BLOCK_SIZE];
    unsigned char plaintext[128];
    unsigned char ciphertext[128];
    unsigned char decryptedtext[128];
    
    printf("Enter plaintext (max 128 characters): ");
    fgets((char *)plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn((char *)plaintext, "\n")] = 0; // Remove newline character

    generate_random_key(key, sizeof(key));
    if (!RAND_bytes(iv, sizeof(iv))) {
        fprintf(stderr, "Error generating IV\n");
        return EXIT_FAILURE;
    }

    printf("Generated Key (hex): ");
    print_hex(key, sizeof(key));
    
    printf("Generated IV (hex): ");
    print_hex(iv, sizeof(iv));

    aes_encrypt(plaintext, ciphertext, key, iv);
    printf("Ciphertext (hex): ");
    print_hex(ciphertext, sizeof(ciphertext));

    aes_decrypt(ciphertext, decryptedtext, key, iv);
    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}