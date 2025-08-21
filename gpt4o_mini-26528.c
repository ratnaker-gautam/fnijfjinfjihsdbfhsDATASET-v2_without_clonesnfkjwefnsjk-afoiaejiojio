//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1024

void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = 'A' + rand() % 26; // Generate a random uppercase letter
    }
    key[length] = '\0'; // Null-terminate the key
}

void encrypt(const char *plaintext, const char *key, char *ciphertext) {
    int text_length = strlen(plaintext);
    for (int i = 0; i < text_length; i++) {
        // Simple encryption by shifting characters with the key
        ciphertext[i] = (plaintext[i] + key[i % strlen(key)]) % 256; // Wrap around using modulo 256
    }
    ciphertext[text_length] = '\0'; // Null-terminate the ciphertext
}

void decrypt(const char *ciphertext, const char *key, char *decryptedtext) {
    int text_length = strlen(ciphertext);
    for (int i = 0; i < text_length; i++) {
        // Simple decryption by shifting characters back with the key
        decryptedtext[i] = (ciphertext[i] - key[i % strlen(key)] + 256) % 256; // Wrap around using modulo 256
    }
    decryptedtext[text_length] = '\0'; // Null-terminate the decrypted text
}

void print_bytes(const char *label, const char *data, int length) {
    printf("%s: ", label);
    for (int i = 0; i < length; i++) {
        printf("%02X ", (unsigned char)data[i]); // Print in hexadecimal
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    char key[16];
    generate_key(key, 15); // Generate a random key of length 15

    char plaintext[MAX_SIZE];
    printf("Enter the plaintext (max %d characters): ", MAX_SIZE - 1);
    fgets(plaintext, MAX_SIZE, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove newline character

    char ciphertext[MAX_SIZE];
    encrypt(plaintext, key, ciphertext);

    printf("Original Text: %s\n", plaintext);
    print_bytes("Key", key, strlen(key));
    print_bytes("Encrypted Text", ciphertext, strlen(plaintext));

    char decryptedtext[MAX_SIZE];
    decrypt(ciphertext, key, decryptedtext);

    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}