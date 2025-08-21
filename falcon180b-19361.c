//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random key of length 'length'
void generate_key(char *key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' + (key[i % strlen(key)] - 'a')) % 26 + 'a';
        }
    }
}

// Function to decrypt the message using the key
void decrypt(char *message, char *key) {
    int message_length = strlen(message);
    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' - (key[i % strlen(key)] - 'a' + 26) % 26) % 26 + 'a';
        }
    }
}

int main() {
    char message[100], key[100];

    // Generate a random key
    generate_key(key, 10);

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, 100, stdin);

    // Encrypt the message
    encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}