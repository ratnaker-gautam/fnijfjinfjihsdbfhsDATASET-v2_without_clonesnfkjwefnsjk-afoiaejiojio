//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to encrypt message using Caesar cipher
void encrypt(char* message, char* key, char* encrypted_message) {
    int i, j;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = (tolower(message[i]) - tolower(key[0])) % 26 + tolower(key[0]);
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[i] = '\0';
}

// Function to decrypt message using Caesar cipher
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int i, j;
    for (i = 0; encrypted_message[i]!= '\0'; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[i] = (tolower(encrypted_message[i]) - tolower(key[0])) % 26 + tolower(key[0]);
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[i] = '\0';
}

// Function to generate random key of given length
void generate_key(char* key, int length) {
    int i;
    for (i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[i] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH], encrypted_message[MAX_MESSAGE_LENGTH], decrypted_message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get message and key from user
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    printf("Enter encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Encrypt message
    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt message
    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}