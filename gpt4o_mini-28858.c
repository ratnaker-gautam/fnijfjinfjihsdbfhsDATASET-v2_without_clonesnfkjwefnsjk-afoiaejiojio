//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// Function to handle encryption
void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    AES_set_encrypt_key(key, 128, &encryptKey);
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// Function to handle decryption
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY decryptKey;
    AES_set_decrypt_key(key, 128, &decryptKey);
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

// Helper function to print data in hex format
void printHex(unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    // Key and plaintext initialization
    unsigned char key[16] = "0123456789abcdef"; // 128-bit key
    unsigned char plaintext[16] = "Hello, World!!!"; // Must be 16 bytes for AES
    unsigned char ciphertext[16]; // Buffer to hold the ciphertext
    unsigned char decryptedtext[16]; // Buffer to hold the decrypted text

    printf("Original plaintext: %s\n", plaintext);
    
    // Encrypting the plaintext
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: ");
    printHex(ciphertext, sizeof(ciphertext)); // Print ciphertext in hex

    // Decrypting the ciphertext back to plaintext
    decrypt(ciphertext, key, decryptedtext);
    decryptedtext[15] = '\0'; // Null-terminate the decrypted string
    printf("Decrypted text: %s\n", decryptedtext);

    // Verify that the decrypted text matches the original plaintext
    if (strcmp((char *)plaintext, (char *)decryptedtext) == 0) {
        printf("Decryption successful, text matches!\n");
    } else {
        printf("Decryption failed, text does not match!\n");
    }

    return 0;
}