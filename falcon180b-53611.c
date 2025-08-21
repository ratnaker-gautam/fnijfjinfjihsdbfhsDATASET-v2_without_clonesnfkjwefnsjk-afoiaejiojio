//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 100

// Function to encrypt message using Caesar cipher
void encrypt(char* message, int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = toupper(message[i] + key - 65);
            } else {
                message[i] = toupper(message[i] + key - 97);
            }
        }
    }
}

// Function to decrypt message using Caesar cipher
void decrypt(char* message, int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = toupper(message[i] - key - 65);
            } else {
                message[i] = toupper(message[i] - key - 97);
            }
        }
    }
}

// Function to generate a random key
void generate_key(char* key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 65;
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int choice;
    int key_length;

    // Generate a random key
    generate_key(key);

    // Get the message and its length
    printf("Enter the message: ");
    scanf("%s", message);
    printf("Message length: %d\n", strlen(message));

    // Get the key length
    printf("Enter the key length (1-16): ");
    scanf("%d", &key_length);

    // Generate a new key of the specified length
    char new_key[MAX_KEY_LENGTH];
    generate_key(new_key);

    // Encrypt the message using the new key
    encrypt(message, atoi(new_key));

    // Decrypt the message using the new key
    decrypt(message, atoi(new_key));

    // Print the encrypted and decrypted messages
    printf("Encrypted message: %s\n", message);
    printf("Decrypted message: %s\n", message);

    return 0;
}