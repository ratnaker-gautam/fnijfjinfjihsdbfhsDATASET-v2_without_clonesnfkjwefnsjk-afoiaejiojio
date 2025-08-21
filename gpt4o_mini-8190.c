//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/sha.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_KEY_SIZE 256
#define AES_BLOCK_SIZE 16
#define IV_SIZE AES_BLOCK_SIZE

void handleErrors() {
    fprintf(stderr, "An error occurred.\n");
    exit(EXIT_FAILURE);
}

// A function to generate a SHA-256 hash of the input data
void sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256((unsigned char*)input, strlen(input), output);
}

// A function to encrypt plaintext using AES encryption
void aes_encrypt(const unsigned char *key, const unsigned char *iv, const unsigned char *plaintext, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE, &encryptKey) < 0)
        handleErrors();

    // Padding plaintext
    int padding_len = AES_BLOCK_SIZE - (strlen((const char*)plaintext) % AES_BLOCK_SIZE);
    unsigned char padded_plaintext[AES_BLOCK_SIZE * ((strlen((const char*)plaintext) / AES_BLOCK_SIZE) + 1)];
    strncpy((char*)padded_plaintext, (const char*)plaintext, strlen((const char*)plaintext));
    
    for(int i = 0; i < padding_len; i++) {
        padded_plaintext[strlen((const char*)plaintext) + i] = padding_len;
    }
    
    // Encrypt
    AES_cbc_encrypt(padded_plaintext, ciphertext, sizeof(padded_plaintext), &encryptKey, (unsigned char*)iv, AES_ENCRYPT);
}

// A function to decrypt AES encrypted data
void aes_decrypt(const unsigned char *key, const unsigned char *iv, const unsigned char *ciphertext, unsigned char *plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, AES_KEY_SIZE, &decryptKey) < 0)
        handleErrors();

    unsigned char decrypted[AES_BLOCK_SIZE * 128]; // Assume maximum decrypted size
    AES_cbc_encrypt(ciphertext, decrypted, sizeof(ciphertext), &decryptKey, (unsigned char*)iv, AES_DECRYPT);

    // Remove padding
    int padding_len = decrypted[AES_BLOCK_SIZE * 128 - 1];
    for(int i = 0; i < padding_len; i++) {
        decrypted[AES_BLOCK_SIZE * 128 - 1 - i] = 0;
    }

    strcpy((char*)plaintext, (const char*)decrypted);
}

// A simple function to generate a random key and iv
void generate_key_iv(unsigned char *key, unsigned char *iv) {
    if (!RAND_bytes(key, AES_KEY_SIZE / 8)) handleErrors();
    if (!RAND_bytes(iv, IV_SIZE)) handleErrors();
}

// Main function to demonstrate encryption and decryption
int main() {
    // Input data
    const char *text = "This is a secret message.";
    unsigned char key[AES_KEY_SIZE / 8];
    unsigned char iv[IV_SIZE];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    // Generate key and iv
    generate_key_iv(key, iv);
    
    // Generate SHA-256 hash
    sha256(text, hash);
    
    unsigned char ciphertext[128]; // Buffer for ciphertext
    unsigned char decryptedtext[128]; // Buffer for decrypted text
    
    // Encrypt the text
    printf("Original Text: %s\n", text);
    aes_encrypt(key, iv, (unsigned char*)text, ciphertext);
    
    // Decrypt the ciphertext
    aes_decrypt(key, iv, ciphertext, decryptedtext);
    
    // Output results
    printf("Encrypted Text (hex): ");
    for(int i = 0; i < sizeof(ciphertext); i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");
    
    printf("Decrypted Text: %s\n", decryptedtext);
    
    printf("SHA-256 Hash: ");
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    
    return 0;
}