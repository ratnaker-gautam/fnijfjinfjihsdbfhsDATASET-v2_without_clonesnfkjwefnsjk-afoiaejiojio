//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_MESSAGE_SIZE 1000

// Function to encrypt the message using Caesar cipher
void encrypt(char* message, int key, char* encrypted_message) {
    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                encrypted_message[i] = message[i] + key - 65;
            } else {
                encrypted_message[i] = message[i] + key - 97;
            }
        } else {
            encrypted_message[i] = message[i];
        }
        i++;
    }
    encrypted_message[i] = '\0';
}

// Function to decrypt the message using Caesar cipher
void decrypt(char* encrypted_message, int key, char* decrypted_message) {
    int i = 0;
    while (encrypted_message[i]!= '\0') {
        if (isalpha(encrypted_message[i])) {
            if (isupper(encrypted_message[i])) {
                decrypted_message[i] = encrypted_message[i] - key - 65;
            } else {
                decrypted_message[i] = encrypted_message[i] - key - 97;
            }
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
        i++;
    }
    decrypted_message[i] = '\0';
}

// Function to generate a random key
void generate_key(char* key) {
    int i = 0;
    while (i < MAX_KEY_SIZE) {
        key[i] = rand() % 26 + 'A';
        i++;
    }
    key[i] = '\0';
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
    char decrypted_message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter your secret message: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Encrypt the message
    encrypt(message, strlen(key), encrypted_message);

    // Display the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt(encrypted_message, strlen(key), decrypted_message);

    // Display the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}