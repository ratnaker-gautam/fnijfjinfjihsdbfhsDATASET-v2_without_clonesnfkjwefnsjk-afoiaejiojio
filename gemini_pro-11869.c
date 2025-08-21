//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#define BUF_SIZE 4096

// Generates a random 256-bit key.
void generate_key(uint8_t *key) {
    for (int i = 0; i < 32; i++) {
        key[i] = rand() % 256;
    }
}

// Encrypts a message using the provided key.
void encrypt(const uint8_t *key, const char *message, char *encrypted) {
    for (int i = 0; message[i] != '\0'; i++) {
        encrypted[i] = message[i] ^ key[i % 32];
    }
}

// Decrypts a message using the provided key.
void decrypt(const uint8_t *key, const char *encrypted, char *message) {
    for (int i = 0; encrypted[i] != '\0'; i++) {
        message[i] = encrypted[i] ^ key[i % 32];
    }
}

int main() {
    // Generate a random key.
    uint8_t key[32];
    generate_key(key);

    // Get the message to be encrypted from the user.
    char message[BUF_SIZE];
    printf("Enter the message to be encrypted: ");
    fgets(message, BUF_SIZE, stdin);

    // Encrypt the message.
    char encrypted[BUF_SIZE];
    encrypt(key, message, encrypted);
    printf("\nEncrypted message:\n");
    printf("%s\n", encrypted);

    // Decrypt the encrypted message.
    char decrypted[BUF_SIZE];
    decrypt(key, encrypted, decrypted);
    printf("\nDecrypted message:\n");
    printf("%s\n", decrypted);

    return 0;
}