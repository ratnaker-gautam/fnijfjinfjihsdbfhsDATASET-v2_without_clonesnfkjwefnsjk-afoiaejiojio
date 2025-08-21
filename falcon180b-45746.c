//Falcon-180B DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];
    int key_length;
    int message_length;

    // Generate a random key
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key_length = strlen(key);

    // Get the message from the user
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    // Encrypt the message using the key
    for (int i = 0; i < message_length; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encrypted_message[i] = (message[i] - 'a' + key_length) % 26 + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encrypted_message[i] = (message[i] - 'A' + key_length) % 26 + 'a';
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0';

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message using the key
    for (int i = 0; i < message_length; i++) {
        if (encrypted_message[i] >= 'a' && encrypted_message[i] <= 'z') {
            decrypted_message[i] = (encrypted_message[i] - 'a' - key_length + 26) % 26 + 'a';
        } else if (encrypted_message[i] >= 'A' && encrypted_message[i] <= 'Z') {
            decrypted_message[i] = (encrypted_message[i] - 'A' - key_length + 26) % 26 + 'a';
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[message_length] = '\0';

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}