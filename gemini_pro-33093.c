//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom XOR cipher
unsigned char* xor_cipher(unsigned char* plaintext, unsigned char* key, size_t len) {
    unsigned char* ciphertext = malloc(len);
    for (size_t i = 0; i < len; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % strlen(key)];
    }
    return ciphertext;
}

// Custom substitution cipher
unsigned char* substitution_cipher(unsigned char* plaintext, unsigned char* mapping, size_t len) {
    unsigned char* ciphertext = malloc(len);
    for (size_t i = 0; i < len; i++) {
        ciphertext[i] = mapping[plaintext[i]];
    }
    return ciphertext;
}

int main() {
    // Plaintext message
    char* plaintext = "Hello, world!";
    size_t plaintext_len = strlen(plaintext);

    // Key for XOR cipher
    char* key = "secret";
    size_t key_len = strlen(key);

    // Mapping for substitution cipher
    unsigned char mapping[256];
    for (int i = 0; i < 256; i++) {
        mapping[i] = (i + 13) % 256;
    }

    // Apply XOR cipher
    unsigned char* xor_ciphertext = xor_cipher((unsigned char*)plaintext, (unsigned char*)key, plaintext_len);

    // Apply substitution cipher
    unsigned char* substitution_ciphertext = substitution_cipher(xor_ciphertext, mapping, plaintext_len);

    // Print encrypted message
    printf("Encrypted message: %s\n", substitution_ciphertext);

    // Decrypt the message using the same techniques in reverse order
    unsigned char* decrypted_plaintext = substitution_cipher(substitution_ciphertext, mapping, plaintext_len);
    unsigned char* final_plaintext = xor_cipher(decrypted_plaintext, (unsigned char*)key, plaintext_len);

    // Check if decryption was successful
    if (strcmp(final_plaintext, plaintext) == 0) {
        printf("Decryption successful!\n");
    } else {
        printf("Decryption failed!\n");
    }

    // Free allocated memory
    free(xor_ciphertext);
    free(substitution_ciphertext);
    free(decrypted_plaintext);
    free(final_plaintext);

    return 0;
}