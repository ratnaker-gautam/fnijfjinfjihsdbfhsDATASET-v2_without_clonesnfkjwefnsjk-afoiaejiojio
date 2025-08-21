//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 32
#define MAX_MESSAGE_SIZE 1024

// Function to encrypt the message using the given key
void encrypt(char* message, char* key, char* encrypted_message) {
    int i, j;
    int key_index = 0;

    for (i = 0; i < strlen(message); i++) {
        encrypted_message[i] = message[i] ^ key[key_index];
        key_index = (key_index + 1) % MAX_KEY_SIZE;
    }
}

// Function to decrypt the message using the given key
void decrypt(char* encrypted_message, char* key, char* message) {
    int i, j;
    int key_index = 0;

    for (i = 0; i < strlen(encrypted_message); i++) {
        message[i] = encrypted_message[i] ^ key[key_index];
        key_index = (key_index + 1) % MAX_KEY_SIZE;
    }
}

// Function to generate a random key of given size
void generate_key(char* key, int size) {
    int i;

    for (i = 0; i < size; i++) {
        key[i] = rand() % 256;
    }
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Generate a random key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt the message using the key
    encrypt(message, key, encrypted_message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message using the key
    decrypt(encrypted_message, key, message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}