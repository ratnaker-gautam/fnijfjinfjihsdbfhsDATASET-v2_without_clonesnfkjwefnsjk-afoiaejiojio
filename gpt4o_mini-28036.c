//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to perform SHA256 hashing
void hash_SHA256(const char *input, unsigned char *output) {
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, input, strlen(input));
    SHA256_Final(output, &sha256);
}

// Function to convert hash to hexadecimal string
void to_hex_string(const unsigned char *hash, char *output) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
    output[SHA256_DIGEST_LENGTH * 2] = '\0'; // Null-terminate the string
}

// Function to encrypt the input using a simple Caesar Cipher
void caesar_cipher(const char *input, char *output, int shift) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            output[i] = (c + shift - 'A') % 26 + 'A';
        } else if (c >= 'a' && c <= 'z') {
            output[i] = (c + shift - 'a') % 26 + 'a';
        } else {
            output[i] = c; // Non-alphabetic characters are unchanged
        }
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Function to decrypt the input using Caesar Cipher
void caesar_decipher(const char *input, char *output, int shift) {
    caesar_cipher(input, output, 26 - shift); // Shift for decryption is (26 - shift)
}

// Main function to demonstrate hashing and encryption
int main() {
    char input[256];
    printf("Enter a string to encrypt and hash: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Process for SHA256 hashing
    unsigned char hash[SHA256_DIGEST_LENGTH];
    hash_SHA256(input, hash);

    // Generate hash string in hexadecimal format
    char hash_output[SHA256_DIGEST_LENGTH * 2 + 1];
    to_hex_string(hash, hash_output);
    printf("SHA256 Hash: %s\n", hash_output);

    // Process for Caesar Cipher encryption
    int shift = 4; // Example shift
    char encrypted[256];
    caesar_cipher(input, encrypted, shift);
    printf("Encrypted String (Caesar Cipher with shift %d): %s\n", shift, encrypted);

    // Process for Caesar Cipher decryption
    char decrypted[256];
    caesar_decipher(encrypted, decrypted, shift);
    printf("Decrypted String: %s\n", decrypted);

    return 0;
}