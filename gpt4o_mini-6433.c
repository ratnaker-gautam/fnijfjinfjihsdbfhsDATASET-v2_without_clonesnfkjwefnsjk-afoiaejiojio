//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random key
void generateKey(char *key, int length) {
    static const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                      "abcdefghijklmnopqrstuvwxyz"
                                      "0123456789";
    for (int i = 0; i < length; i++) {
        key[i] = characters[rand() % (sizeof(characters) - 1)];
    }
    key[length] = '\0'; // null terminate the string
}

// Function to encrypt the plaintext using the key
void encrypt(char *plaintext, char *key, char *ciphertext) {
    int len = strlen(plaintext);
    for (int i = 0; i < len; i++) {
        // Simple XOR encryption
        ciphertext[i] = plaintext[i] ^ key[i % strlen(key)];
    }
    ciphertext[len] = '\0'; // null terminate the string
}

// Function to decrypt the ciphertext using the key
void decrypt(char *ciphertext, char *key, char *plaintext) {
    int len = strlen(ciphertext);
    for (int i = 0; i < len; i++) {
        // Simple XOR decryption (same as encryption)
        plaintext[i] = ciphertext[i] ^ key[i % strlen(key)];
    }
    plaintext[len] = '\0'; // null terminate the string
}

int main() {
    srand(time(0)); // Seed the random number generator

    char key[16]; // Key will be 15 characters long + 1 for null terminator
    generateKey(key, 15);

    char plaintext[256];
    char ciphertext[256];
    char decryptedtext[256];

    printf("Enter the plaintext to encrypt (max 255 chars): ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove trailing newline

    printf("Generated Key: %s\n", key);

    // Encrypt the plaintext
    encrypt(plaintext, key, ciphertext);
    printf("Encrypted Text: ");
    for (int i = 0; i < strlen(plaintext); i++) {
        printf("%02X", (unsigned char)ciphertext[i]);
    }
    printf("\n");

    // Decrypt the ciphertext
    decrypt(ciphertext, key, decryptedtext);
    printf("Decrypted Text: %s\n", decryptedtext);

    return 0;
}