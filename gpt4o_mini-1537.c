//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/sha.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

#define AES_BLOCK_SIZE 16
#define KEY_SIZE 32 // 256 bits

void handleErrors() {
    fprintf(stderr, "An error occurred!\n");
    exit(EXIT_FAILURE);
}

void printHex(const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

// Key derivation using SHA-256
void deriveKey(const char* password, uint8_t* key) {
    SHA256((const unsigned char*)password, strlen(password), key);
}

// AES encryption function
void aes_encrypt(const uint8_t* plaintext, const uint8_t* key, uint8_t* ciphertext) {
    AES_KEY encryptKey;
    if (AES_set_encrypt_key(key, KEY_SIZE * 8, &encryptKey) < 0) {
        handleErrors();
    }
    AES_encrypt(plaintext, ciphertext, &encryptKey);
}

// AES decryption function
void aes_decrypt(const uint8_t* ciphertext, const uint8_t* key, uint8_t* plaintext) {
    AES_KEY decryptKey;
    if (AES_set_decrypt_key(key, KEY_SIZE * 8, &decryptKey) < 0) {
        handleErrors();
    }
    AES_decrypt(ciphertext, plaintext, &decryptKey);
}

// Padding function for AES
size_t pad_string(const uint8_t* input, size_t input_len, uint8_t* output) {
    size_t pad = AES_BLOCK_SIZE - (input_len % AES_BLOCK_SIZE);
    size_t padded_size = input_len + pad;
    memcpy(output, input, input_len);
    memset(output + input_len, pad, pad);
    return padded_size;
}

// Unpadding function for AES
size_t unpad_string(const uint8_t* input, size_t input_len, uint8_t* output) {
    size_t pad = input[input_len - 1];
    if (pad > AES_BLOCK_SIZE) {
        handleErrors();
    }
    memcpy(output, input, input_len - pad);
    return input_len - pad;
}

int main() {
    const char* password = "SuperSecretPassword!";
    uint8_t key[KEY_SIZE];
    uint8_t plaintext[AES_BLOCK_SIZE] = "Hello, World!";
    uint8_t ciphertext[AES_BLOCK_SIZE];
    uint8_t decryptedtext[AES_BLOCK_SIZE + 1]; // +1 for null terminator

    // Derive key from password
    deriveKey(password, key);
    printf("Derived Key: ");
    printHex(key, sizeof(key));

    // Pad and encrypt
    uint8_t padded_plaintext[AES_BLOCK_SIZE];
    size_t padded_length = pad_string(plaintext, strlen((char*)plaintext), padded_plaintext);
    aes_encrypt(padded_plaintext, key, ciphertext);

    printf("Ciphertext: ");
    printHex(ciphertext, AES_BLOCK_SIZE);

    // Decrypt
    uint8_t decrypted_ciphertext[AES_BLOCK_SIZE];
    aes_decrypt(ciphertext, key, decrypted_ciphertext);

    // Unpad
    size_t unpadded_length = unpad_string(decrypted_ciphertext, padded_length, decryptedtext);
    decryptedtext[unpadded_length] = '\0'; // Null terminate the decrypted string

    printf("Decrypted Text: %s\n", decryptedtext);
    return 0;
}