//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

// Function to encrypt the message using Caesar cipher
void encrypt(char* message, char* key, char* encrypted_message) {
    int i = 0, j = 0, key_index = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            encrypted_message[j] = tolower(message[i]) + key[key_index];
            key_index++;
            if (key_index == strlen(key)) {
                key_index = 0;
            }
            j++;
        } else {
            encrypted_message[j] = message[i];
            j++;
        }
        i++;
    }
    encrypted_message[j] = '\0';
}

// Function to decrypt the message using Caesar cipher
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int i = 0, j = 0, key_index = 0;
    while (encrypted_message[i]!= '\0') {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[j] = encrypted_message[i] - key[key_index];
            key_index++;
            if (key_index == strlen(key)) {
                key_index = 0;
            }
            j++;
        } else {
            decrypted_message[j] = encrypted_message[i];
            j++;
        }
        i++;
    }
    decrypted_message[j] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character from message

    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0'; // Remove newline character from key

    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}