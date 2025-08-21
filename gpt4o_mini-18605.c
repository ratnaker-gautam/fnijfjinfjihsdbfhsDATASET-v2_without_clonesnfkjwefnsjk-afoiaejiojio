//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 16  // AES-128 uses a 16 byte key
#define AES_BLOCK_SIZE 16   // Block size in bytes

// Function to handle error messages
void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

// Function to generate a random AES key
void generateAESKey(unsigned char *key) {
    if (!RAND_bytes(key, AES_KEY_LENGTH)) {
        handleErrors();
    }
}

// Function to encrypt plaintext using AES
void encryptAES(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, 128, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// Function to decrypt ciphertext using AES
void decryptAES(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, 128, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

int main() {
    unsigned char key[AES_KEY_LENGTH];
    unsigned char plaintext[AES_BLOCK_SIZE] = "Hello World!123"; // Input plaintext (must be 16 bytes)
    unsigned char ciphertext[AES_BLOCK_SIZE];
    unsigned char decryptedtext[AES_BLOCK_SIZE];

    // Generate a random key
    generateAESKey(key);
    printf("Generated AES Key: ");
    for (int i = 0; i < AES_KEY_LENGTH; i++) {
        printf("%02x", key[i]);
    }
    printf("\n");

    // Encrypt the plaintext
    encryptAES(plaintext, key, ciphertext);
    
    // Print the ciphertext
    printf("Ciphertext: ");
    for (int i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext
    decryptAES(ciphertext, key, decryptedtext);
    
    // Print the decrypted text
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}