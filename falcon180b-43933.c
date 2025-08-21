//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1000

// Function to generate a random key
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char* message, char* key) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' + (int)key[i % strlen(key)]) % 26 + 'a';
        }
    }
}

// Function to decrypt the message using the key
void decrypt(char* message, char* key) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - (int)key[i % strlen(key)] + 26) % 26 + 'a';
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate a random key
    char key[MAX_KEY_LENGTH];
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Encrypt the message
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}