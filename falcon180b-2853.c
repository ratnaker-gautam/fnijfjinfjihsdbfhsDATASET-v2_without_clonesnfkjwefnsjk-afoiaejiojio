//Falcon-180B DATASET v1.0 Category: Encryption ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

// Helper function to print a string in reverse order
void print_reverse(char* str) {
    int i = strlen(str) - 1;
    while (i >= 0) {
        printf("%c", str[i]);
        i--;
    }
}

// Helper function to generate a random string
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Helper function to encrypt the message using the key
void encrypt(char* message, char* key, char* encrypted_message) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int encrypted_message_length = message_length + 1; // +1 for null terminator
    encrypted_message[encrypted_message_length - 1] = '\0';

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_length];
    }
}

// Helper function to decrypt the message using the key
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    int decrypted_message_length = encrypted_message_length;

    for (int i = 0; i < encrypted_message_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % key_length];
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    // Get input message from user
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Generate random key
    generate_key(key, strlen(message));

    // Encrypt the message using the key
    encrypt(message, key, encrypted_message);

    // Print encrypted message in reverse order
    printf("Encrypted message: ");
    print_reverse(encrypted_message);
    printf("\n");

    // Decrypt the message using the same key
    decrypt(encrypted_message, key, decrypted_message);

    // Print decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}