//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to compute SHA-256 hash
void compute_sha256(const char *input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256((unsigned char *)input, strlen(input), output);
}

// Function to convert byte array to hex string
void bytes_to_hex_string(const unsigned char *bytes, char *hex_string, size_t length) {
    for (size_t i = 0; i < length; i++) {
        sprintf(hex_string + (i * 2), "%02x", bytes[i]);
    }
    hex_string[length * 2] = '\0'; // Null-terminate the hex string
}

// Function to encrypt data using simple XOR cipher
void xor_encrypt(const char *input, const char *key, char *output) {
    size_t input_len = strlen(input);
    size_t key_len = strlen(key);
    for (size_t i = 0; i < input_len; i++) {
        output[i] = input[i] ^ key[i % key_len];
    }
    output[input_len] = '\0'; // Null-terminate the output string
}

// Function to decrypt data using simple XOR cipher
void xor_decrypt(const char *input, const char *key, char *output) {
    xor_encrypt(input, key, output); // XOR encryption is symmetric
}

// Function to demonstrate cryptography usage
void cryptography_demo() {
    const char *plaintext = "Hello, World!";
    const char *key = "secretkey";
    char encrypted[256];
    char decrypted[256];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char hash_hex[SHA256_DIGEST_LENGTH * 2 + 1];

    // Encrypt the plaintext
    xor_encrypt(plaintext, key, encrypted);
    printf("Plaintext: %s\n", plaintext);
    printf("Encrypted: %s\n", encrypted);

    // Decrypt the encrypted text
    xor_decrypt(encrypted, key, decrypted);
    printf("Decrypted: %s\n", decrypted);

    // Compute SHA-256 hash of the plaintext
    compute_sha256(plaintext, hash);
    bytes_to_hex_string(hash, hash_hex, SHA256_DIGEST_LENGTH);
    printf("SHA-256 Hash: %s\n", hash_hex);
}

int main() {
    printf("Cryptography Implementation Example\n");
    cryptography_demo();
    return 0;
}