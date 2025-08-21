//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

// Function to generate a random secret key
void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = 'a' + (rand() % 26);
    }
}

// Function to encrypt a message
void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        j = (message[i] - 'a') + (key[i % strlen(key)] - 'a');
        message[i] = j % 26 + 'a';
    }
}

// Function to decrypt a message
void decrypt(char *message, char *key) {
    int i, j;
    for (i = 0; i < strlen(message); i++) {
        j = (message[i] - 'a') - (key[i % strlen(key)] - 'a');
        message[i] = j % 26 + 'a';
    }
}

int main() {
    char message[] = "Hello, world!";
    char key[] = "abcdefghijklmnopqrstuvwxyz";
    char encrypted_message[MAX_MESSAGE_LENGTH];

    // Encrypt the message
    encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt(encrypted_message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}