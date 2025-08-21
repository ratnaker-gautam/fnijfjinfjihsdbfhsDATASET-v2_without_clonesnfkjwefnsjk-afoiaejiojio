//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/aes.h>

// Function to generate a random key
void generate_random_key(unsigned char *key) {
    RAND_bytes(key, AES_BLOCK_SIZE);
}

// Function to encrypt data using AES-256 in CBC mode
int aes_encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key, unsigned char *iv, unsigned char *ciphertext) {
    // Create a new AES context
    AES_KEY aes_key;

    // Set the encryption key
    AES_set_encrypt_key(key, 256, &aes_key);

    // Initialize the CBC mode
    AES_cbc_encrypt(plaintext, ciphertext, plaintext_len, &aes_key, iv, AES_ENCRYPT);

    // Return the ciphertext length
    return plaintext_len;
}

// Function to decrypt data using AES-256 in CBC mode
int aes_decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key, unsigned char *iv, unsigned char *plaintext) {
    // Create a new AES context
    AES_KEY aes_key;

    // Set the decryption key
    AES_set_decrypt_key(key, 256, &aes_key);

    // Initialize the CBC mode
    AES_cbc_encrypt(ciphertext, plaintext, ciphertext_len, &aes_key, iv, AES_DECRYPT);

    // Return the plaintext length
    return ciphertext_len;
}

// Main function
int main() {
    // Generate a random key
    unsigned char key[AES_BLOCK_SIZE];
    generate_random_key(key);

    // Generate a random initialization vector (IV)
    unsigned char iv[AES_BLOCK_SIZE];
    RAND_bytes(iv, AES_BLOCK_SIZE);

    // Plaintext to be encrypted
    char *plaintext = "This is a secret message.";

    // Encrypt the plaintext using AES-256 in CBC mode
    unsigned char ciphertext[strlen(plaintext)];
    int ciphertext_len = aes_encrypt((unsigned char *)plaintext, strlen(plaintext), key, iv, ciphertext);

    // Print the ciphertext
    printf("Ciphertext: ");
    for (int i = 0; i < ciphertext_len; i++) {
        printf("%02X", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext using AES-256 in CBC mode
    unsigned char decryptedtext[strlen(plaintext)];
    int decryptedtext_len = aes_decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);

    // Print the decrypted text
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}