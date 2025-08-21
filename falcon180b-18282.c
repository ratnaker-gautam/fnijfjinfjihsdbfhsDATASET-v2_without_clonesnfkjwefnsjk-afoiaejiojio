//Falcon-180B DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_CHAR_SET_LENGTH 26

// Function to generate a random key
void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % MAX_CHAR_SET_LENGTH + 'A';
    }
    key[MAX_KEY_LENGTH] = '\0';
}

// Function to encrypt a message using a key
void encrypt_message(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char encrypted_message[message_length + 1];

    // Encrypt the message
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = (message[i] - 'A' + key[i % key_length] - 'A') % 26 + 'A';
        } else {
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0';

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt an encrypted message using a key
void decrypt_message(char *encrypted_message, char *key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    char decrypted_message[encrypted_message_length + 1];

    // Decrypt the message
    for (int i = 0; i < encrypted_message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[i] = (encrypted_message[i] - key[i % key_length] - 'A' + 26) % 26 + 'A';
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[encrypted_message_length] = '\0';

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[1000];
    char key[MAX_KEY_LENGTH];

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter a message to encrypt: ");
    fgets(message, 1000, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Encrypt the message
    encrypt_message(message, key);

    // Decrypt the encrypted message
    decrypt_message(message, key);

    return 0;
}