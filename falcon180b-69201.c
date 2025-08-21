//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1000

// Function to convert a string to uppercase
void string_to_uppercase(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        str[i] = toupper(str[i]);
        i++;
    }
}

// Function to generate a random key
void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt a message using the Caesar cipher
void encrypt_message(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + key[j] - 'A') % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + key[j] - 'A') % 26 + 'a';
            }
        }
        j = (j + 1) % MAX_KEY_LENGTH;
    }
}

// Function to decrypt a message using the Caesar cipher
void decrypt_message(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (message[i] - 'A' + 'Z' - key[j]) % 26 + 'A';
            } else {
                message[i] = (message[i] - 'a' + 'z' - key[j]) % 26 + 'a';
            }
        }
        j = (j + 1) % MAX_KEY_LENGTH;
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get message and key from user input
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    printf("Enter encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Convert message and key to uppercase
    string_to_uppercase(message);
    string_to_uppercase(key);

    // Generate a random key if the user input is too short
    if (strlen(key) < MAX_KEY_LENGTH) {
        generate_key(key);
    }

    // Encrypt message using the Caesar cipher
    encrypt_message(message, key);

    // Print encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt message using the Caesar cipher
    decrypt_message(message, key);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}