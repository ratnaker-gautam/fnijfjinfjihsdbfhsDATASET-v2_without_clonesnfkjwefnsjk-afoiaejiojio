//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 64
#define MAX_BLOCK_SIZE 64

// Function prototypes
int generate_key(char *key);
int encrypt(char *key, char *message, char *cipher);
int decrypt(char *key, char *cipher, char *message);

int main() {
    char key[MAX_KEY_SIZE];
    char message[MAX_BLOCK_SIZE];
    char cipher[MAX_BLOCK_SIZE];

    // Generate a random key
    generate_key(key);

    // Prompt user for a message to encrypt
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_BLOCK_SIZE, stdin);

    // Encrypt the message
    encrypt(key, message, cipher);

    // Print the encrypted message
    printf("Encrypted message: %s\n", cipher);

    // Decrypt the message
    decrypt(key, cipher, message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

// Function to generate a random key
int generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
    return 0;
}

// Function to encrypt the message using the key
int encrypt(char *key, char *message, char *cipher) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            cipher[j] = (message[i] + key[i % strlen(key)]) % 26 + 'a';
            j++;
        }
    }
    cipher[j] = '\0';
    return 0;
}

// Function to decrypt the message using the key
int decrypt(char *key, char *cipher, char *message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(cipher); i++) {
        if (isalpha(cipher[i])) {
            message[j] = (cipher[i] - key[i % strlen(key)]) % 26 + 'a';
            j++;
        }
    }
    message[j] = '\0';
    return 0;
}