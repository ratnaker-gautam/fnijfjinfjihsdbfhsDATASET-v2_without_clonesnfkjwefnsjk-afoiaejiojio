//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

// Function prototypes
void generate_key(char *key);
void encrypt(char *key, char *message);
void decrypt(char *key, char *message);

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter the message to be encrypted:\n");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Encrypt the message
    encrypt(key, message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(key, message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

void generate_key(char *key) {
    // Generate a random key consisting of uppercase letters and digits
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        char c = (rand() % 2)? 'A' : '0';
        key[i] = c;
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt(char *key, char *message) {
    // Encrypt the message using the key
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c - 'A' + (int)key[i % strlen(key)]) % 26 + 'A';
        }
        message[i] = c;
    }
}

void decrypt(char *key, char *message) {
    // Decrypt the message using the key
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c - 'A' - (int)key[i % strlen(key)]) % 26 + 'A';
        }
        message[i] = c;
    }
}