//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 256 // AES key size in bits
#define AES_BLOCK_SIZE 16 // AES block size in bytes

void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_SIZE / 8)) {
        handleErrors();
    }
}

void aes_encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY enc_key;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE, &enc_key) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &enc_key);
}

void aes_decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY dec_key;
    if (AES_set_decrypt_key(key, AES_KEY_SIZE, &dec_key) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &dec_key);
}

int main() {
    unsigned char key[AES_KEY_SIZE / 8]; // AES key
    unsigned char plaintext[AES_BLOCK_SIZE]; // Input buffer (must be AES_BLOCK_SIZE)
    unsigned char ciphertext[AES_BLOCK_SIZE]; // Output buffer for ciphertext
    unsigned char decryptedtext[AES_BLOCK_SIZE]; // Output buffer for decrypted text
    
    // Sample plaintext (must be exactly AES_BLOCK_SIZE)
    strncpy((char *)plaintext, "Hello, World123", AES_BLOCK_SIZE); // "Hello, World!" + some padding to fit
    
    printf("Plaintext: %s\n", plaintext);

    // Generate a random key
    generate_key(key);
    printf("Generated AES Key: ");
    for(int i = 0; i < AES_KEY_SIZE / 8; i++) {
        printf("%02x", key[i]);
    }
    printf("\n");

    // Encrypt the plaintext
    aes_encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: ");
    for(int i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext
    aes_decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}