//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_LENGTH 256 // AES key length
#define AES_BLOCK_SIZE 16   // AES block size in bytes
#define CONFIG_FILENAME "config.txt"

void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

// Function to read configuration settings
void read_config(const char* filename, unsigned char* key, unsigned char* iv) {
    FILE* config_file = fopen(filename, "r");
    if (!config_file) {
        perror("Could not open config file");
        exit(EXIT_FAILURE);
    }
    
    fscanf(config_file, "%32s", key); // Read the key
    fscanf(config_file, "%16s", iv);   // Read the IV
    fclose(config_file);
}

// Function to encrypt data using AES
void aes_encrypt(const unsigned char* plaintext, unsigned char* ciphertext, 
                 const unsigned char* key, const unsigned char* iv) {
    AES_KEY encrypt_key;
    if (AES_set_encrypt_key(key, AES_KEY_LENGTH, &encrypt_key) < 0) {
        handleErrors();
    }
    
    AES_cbc_encrypt(plaintext, ciphertext, AES_BLOCK_SIZE, &encrypt_key, (unsigned char*)iv, AES_ENCRYPT);
}

// Function to decrypt data using AES
void aes_decrypt(const unsigned char* ciphertext, unsigned char* plaintext, 
                 const unsigned char* key, const unsigned char* iv) {
    AES_KEY decrypt_key;
    if (AES_set_decrypt_key(key, AES_KEY_LENGTH, &decrypt_key) < 0) {
        handleErrors();
    }
    
    AES_cbc_encrypt(ciphertext, plaintext, AES_BLOCK_SIZE, &decrypt_key, (unsigned char*)iv, AES_DECRYPT);
}

int main() {
    unsigned char key[AES_KEY_LENGTH / 8];  // Key buffer
    unsigned char iv[AES_BLOCK_SIZE];         // IV buffer
    unsigned char plaintext[AES_BLOCK_SIZE];  // Plaintext buffer
    unsigned char ciphertext[AES_BLOCK_SIZE]; // Ciphertext buffer

    // Read configuration file for key and IV
    read_config(CONFIG_FILENAME, key, iv);

    // Example plaintext
    printf("Enter a 16-byte plaintext (16 characters): ");
    fgets((char*)plaintext, AES_BLOCK_SIZE, stdin);
    plaintext[strcspn((char*)plaintext, "\n")] = 0; // Remove newline character

    if (strlen((char*)plaintext) != AES_BLOCK_SIZE) {
        fprintf(stderr, "Plaintext must be exactly 16 characters.\n");
        exit(EXIT_FAILURE);
    }

    // Encrypt the plaintext
    aes_encrypt(plaintext, ciphertext, key, iv);
    printf("Encrypted (hex): ");
    for (int i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x ", ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext back
    unsigned char decrypted_plaintext[AES_BLOCK_SIZE];
    aes_decrypt(ciphertext, decrypted_plaintext, key, iv);
    printf("Decrypted: %s\n", decrypted_plaintext);

    return 0;
}