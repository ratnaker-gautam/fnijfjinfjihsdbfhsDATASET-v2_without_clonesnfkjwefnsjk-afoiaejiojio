//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 128

void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

void generate_key(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH / 8)) {
        handleErrors();
    }
}

void aes_encrypt(unsigned char *key, unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY enc_key;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &enc_key) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &enc_key);
}

void aes_decrypt(unsigned char *key, unsigned char *ciphertext, unsigned char *decryptedtext) {
    AES_KEY dec_key;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &dec_key) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, decryptedtext, &dec_key);
}

void printHex(unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8];
    unsigned char plaintext[16];
    unsigned char ciphertext[16];
    unsigned char decryptedtext[16];

    printf("Welcome to the AES Encryption Demo! Ready to explore how encryption works?\n");

    printf("First, let’s generate a secret key... hold on tight!\n");
    generate_key(key);
    printf("Generated Key (hex): ");
    printHex(key, sizeof(key));

    printf("Now, we need a message to encrypt. Please enter 16 characters: ");
    fgets((char *)plaintext, sizeof(plaintext), stdin);
    
    // Remove the newline character added by fgets
    plaintext[strcspn((char *)plaintext, "\n")] = 0;

    if (strlen((char *)plaintext) != 16) {
        fprintf(stderr, "The input must be exactly 16 characters long!\n");
        return EXIT_FAILURE;
    }

    printf("Your input as plaintext is: %s\n", plaintext);
    printf("Let's proceed to encrypt your message...\n");

    aes_encrypt(key, plaintext, ciphertext);
    printf("Encrypted ciphertext (hex): ");
    printHex(ciphertext, sizeof(ciphertext));

    printf("Now, let’s decrypt the message to see what we have...\n");
    aes_decrypt(key, ciphertext, decryptedtext);
    
    printf("Decrypted text: %s\n", decryptedtext);
    
    if (memcmp(plaintext, decryptedtext, sizeof(plaintext)) == 0) {
        printf("Success! The decrypted text matches the original plaintext.\n");
    } else {
        printf("Oops! Something went wrong, the decrypted text does not match the original.\n");
    }

    printf("Thank you for exploring the world of encryption with us!\n");
    return EXIT_SUCCESS;
}