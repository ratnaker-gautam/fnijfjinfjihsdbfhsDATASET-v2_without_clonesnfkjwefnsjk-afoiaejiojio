//Falcon-180B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 100

// Function to encrypt message using Caesar cipher
void encrypt(char* message, char* key, char* encrypted_message) {
    int key_length = strlen(key);
    int message_length = strlen(message);
    int i = 0;

    for (i = 0; i < message_length; i++) {
        char c = tolower(message[i]); // Convert message to lowercase
        if (isalpha(c)) { // Check if character is a letter
            int index = c - 'a'; // Convert character to index (0-25)
            index = (index + key_length) % 26; // Apply key to index
            encrypted_message[i] = (char) (index + 'a'); // Convert index back to character
        } else { // If character is not a letter, leave it as is
            encrypted_message[i] = message[i];
        }
    }
    encrypted_message[message_length] = '\0'; // Add null terminator to end of encrypted message
}

// Function to decrypt message using Caesar cipher
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int key_length = strlen(key);
    int encrypted_message_length = strlen(encrypted_message);
    int i = 0;

    for (i = 0; i < encrypted_message_length; i++) {
        char c = tolower(encrypted_message[i]); // Convert encrypted message to lowercase
        if (isalpha(c)) { // Check if character is a letter
            int index = c - 'a'; // Convert character to index (0-25)
            index = (index - key_length - 1) % 26; // Apply key to index
            decrypted_message[i] = (char) (index + 'a'); // Convert index back to character
        } else { // If character is not a letter, leave it as is
            decrypted_message[i] = encrypted_message[i];
        }
    }
    decrypted_message[encrypted_message_length] = '\0'; // Add null terminator to end of decrypted message
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH + 1];
    char decrypted_message[MAX_MESSAGE_LENGTH + 1];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin); // Read message from user
    message[strcspn(message, "\n")] = '\0'; // Remove newline character from end of message

    printf("Enter a key to encrypt the message with: ");
    fgets(key, MAX_KEY_LENGTH, stdin); // Read key from user
    key[strcspn(key, "\n")] = '\0'; // Remove newline character from end of key

    encrypt(message, key, encrypted_message); // Encrypt message using Caesar cipher
    printf("Encrypted message: %s\n", encrypted_message);

    printf("Enter the key used to encrypt the message: ");
    fgets(key, MAX_KEY_LENGTH, stdin); // Read key from user
    key[strcspn(key, "\n")] = '\0'; // Remove newline character from end of key

    decrypt(encrypted_message, key, decrypted_message); // Decrypt encrypted message using Caesar cipher
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}