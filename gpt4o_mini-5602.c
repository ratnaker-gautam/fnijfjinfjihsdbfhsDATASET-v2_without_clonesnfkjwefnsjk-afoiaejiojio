//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to calculate SHA-256 hash
void calculate_sha256(const char* input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert hash to hexadecimal string
void hash_to_string(unsigned char hash[SHA256_DIGEST_LENGTH], char* outputBuffer) {
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(outputBuffer + (i * 2), "%02x", hash[i]);
    }
}

// Function to perform simple encryption using XOR
void xor_encrypt_decrypt(const char* input, const char* key, char* output) {
    size_t input_length = strlen(input);
    size_t key_length = strlen(key);
    
    for(size_t i = 0; i < input_length; i++) {
        output[i] = input[i] ^ key[i % key_length];
    }
    output[input_length] = '\0'; // null-terminate the output string
}

// Function to demonstrate the use of SHA-256 and XOR encryption
void demonstrate_cryptography(const char* input, const char* key) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    char hashString[SHA256_DIGEST_LENGTH * 2 + 1];
    
    // Calculate SHA-256 Hash
    calculate_sha256(input, hash);
    hash_to_string(hash, hashString);
    
    // Encrypting the input
    char encrypted[256];
    xor_encrypt_decrypt(input, key, encrypted);

    // Decrypting the input
    char decrypted[256];
    xor_encrypt_decrypt(encrypted, key, decrypted);
    
    // Results
    printf("Original Input: %s\n", input);
    printf("Encryption Key: %s\n", key);
    printf("SHA-256 Hash: %s\n", hashString);
    printf("Encrypted Output: %s\n", encrypted);
    printf("Decrypted Output: %s\n", decrypted);
}

int main() {
    const char* input = "Hello World! This is a test for cryptography.";
    const char* key = "mysecretkey";

    demonstrate_cryptography(input, key);
    
    return 0;
}