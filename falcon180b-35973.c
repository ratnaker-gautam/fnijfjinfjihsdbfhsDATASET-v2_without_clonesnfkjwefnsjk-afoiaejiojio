//Falcon-180B DATASET v1.0 Category: Encryption ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int j = 0;

    // Ensure key is not longer than the message
    if (key_length > message_length) {
        printf("Error: Key is too long\n");
        exit(1);
    }

    // Initialize the encrypted message with the first character of the message
    encrypted_message[j++] = toupper(message[0]);

    // Encrypt the rest of the message
    for (int i = 1; i < message_length; i++) {
        char plain_text = toupper(message[i]);
        char cipher_text = '\0';

        // Encrypt each character using the key
        for (int k = 0; k < key_length; k++) {
            if (isalpha(plain_text) && isalpha(key[k])) {
                if (toupper(plain_text) == toupper(key[k])) {
                    cipher_text = plain_text;
                } else {
                    cipher_text = (char) (toupper(plain_text) + (int) key[k] - 65);
                }
            } else if (isalpha(plain_text) && isdigit(key[k])) {
                cipher_text = (char) (toupper(plain_text) + (int) key[k] - 48);
            } else {
                cipher_text = plain_text;
            }
        }

        // Append the cipher text to the encrypted message
        encrypted_message[j++] = cipher_text;
    }

    // Add a null terminator to the encrypted message
    encrypted_message[j] = '\0';

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get the message from the user
    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Remove the newline character from the end of the message
    message[strcspn(message, "\n")] = '\0';

    // Get the key from the user
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    // Remove the newline character from the end of the key
    key[strcspn(key, "\n")] = '\0';

    // Encrypt the message
    encrypt(message, key);

    return 0;
}