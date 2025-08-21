//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 128  // Using 128-bit AES key
#define AES_BLOCK_SIZE 16  // AES block size in bytes
#define BUFFER_SIZE 256     // Buffer size for messages

void handleErrors() {
    fprintf(stderr, "An error occurred during the encryption/decryption process.\n");
    exit(EXIT_FAILURE);
}

// Function to generate a random AES key
void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_SIZE / 8)) {
        handleErrors();
    }
}

// Function to encrypt a message
void encrypt(const unsigned char *key, const unsigned char *plainText, unsigned char *cipherText) {
    AES_KEY enc_key;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE, &enc_key) < 0) {
        handleErrors();
    }

    unsigned char iv[AES_BLOCK_SIZE];
    if (!RAND_bytes(iv, AES_BLOCK_SIZE)) {
        handleErrors();
    }

    AES_cbc_encrypt(plainText, cipherText, BUFFER_SIZE, &enc_key, iv, AES_ENCRYPT);
}

// Function to decrypt a message
void decrypt(const unsigned char *key, const unsigned char *cipherText, unsigned char *plainText) {
    AES_KEY dec_key;
    if (AES_set_decrypt_key(key, AES_KEY_SIZE, &dec_key) < 0) {
        handleErrors();
    }

    unsigned char iv[AES_BLOCK_SIZE];
    // Here we will need to set up the IV in the same way as during encryption
    if (!RAND_bytes(iv, AES_BLOCK_SIZE)) {
        handleErrors();
    }

    AES_cbc_encrypt(cipherText, plainText, BUFFER_SIZE, &dec_key, iv, AES_DECRYPT);
}

int main() {
    printf("Welcome to the Peaceful AES Encryption Program!\n");

    unsigned char key[AES_KEY_SIZE / 8];
    generate_key(key);
    printf("A new AES encryption key has been generated!\n");

    char plainText[BUFFER_SIZE];
    unsigned char cipherText[BUFFER_SIZE];
    unsigned char decryptedText[BUFFER_SIZE];

    // Get user input
    printf("Please enter a message to encrypt: ");
    fgets(plainText, BUFFER_SIZE, stdin);
    plainText[strcspn(plainText, "\n")] = 0; // Remove newline

    // Encrypting the message
    encrypt(key, (unsigned char *)plainText, cipherText);
    printf("Your message has been encrypted successfully!\n");

    // Decrypting the message
    decrypt(key, cipherText, decryptedText);
    decryptedText[strlen(plainText)] = '\0'; // Null terminate

    printf("Your decrypted message is: %s\n", decryptedText);
    printf("Thank you for using our peaceful encryption service. Stay safe!\n");

    return 0;
}