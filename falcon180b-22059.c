//Falcon-180B DATASET v1.0 Category: Encryption ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16

// Function to encrypt a string using a key
void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;
    char encrypted_message[message_length];

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[key_index]; // XOR encryption
        key_index++;
        if (key_index >= KEY_LENGTH) {
            key_index = 0;
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt a string using a key
void decrypt(char* encrypted_message, char* key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_index = 0;
    char decrypted_message[encrypted_message_length];

    for (int i = 0; i < encrypted_message_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[key_index]; // XOR decryption
        key_index++;
        if (key_index >= KEY_LENGTH) {
            key_index = 0;
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[200];
    char key[KEY_LENGTH];

    // Get message from user
    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';

    // Get key from user
    printf("Enter encryption key (16 characters): ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    // Encrypt message using key
    encrypt(message, key);

    // Decrypt encrypted message using key
    decrypt(message, key);

    return 0;
}