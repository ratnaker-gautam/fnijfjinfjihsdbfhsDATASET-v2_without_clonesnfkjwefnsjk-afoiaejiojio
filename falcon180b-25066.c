//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_KEY_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024

// Function prototypes
void generate_key(char *key, int key_length);
void encrypt_message(char *message, char *key, char *encrypted_message);
void decrypt_message(char *encrypted_message, char *key, char *decrypted_message);

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    srand(time(NULL));

    // Generate a random key
    generate_key(key, MAX_KEY_LENGTH);

    // Get the message from the user
    printf("Enter your message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Encrypt the message
    encrypt_message(message, key, encrypted_message);

    // Display the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt_message(encrypted_message, key, decrypted_message);

    // Display the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}

// Generate a random key of length key_length
void generate_key(char *key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

// Encrypt the message using the key
void encrypt_message(char *message, char *key, char *encrypted_message) {
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Convert the message to uppercase
    for (int i = 0; i < message_length; i++) {
        message[i] = toupper(message[i]);
    }

    // Encrypt the message
    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = 'a';
        int key_index = (int) key[i % key_length] - 'a';
        encrypted_message[i] += key_index;
    }
    encrypted_message[message_length] = '\0';
}

// Decrypt the message using the key
void decrypt_message(char *encrypted_message, char *key, char *decrypted_message) {
    int message_length = strlen(encrypted_message);
    int key_length = strlen(key);

    // Decrypt the message
    for (int i = 0; i < message_length; i++) {
        int key_index = (int) key[i % key_length] - 'a';
        decrypted_message[i] = 'a' + (encrypted_message[i] - key_index);
    }
    decrypted_message[message_length] = '\0';
}