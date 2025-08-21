//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define MAX_ENCRYPTED_LENGTH (MAX_MESSAGE_LENGTH + 1)

// Function to generate a random key of length 'length'
void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = (char)(rand() % 26 + 'a');
    }
    key[length] = '\0';
}

// Function to encrypt the message using a key
void encrypt(char *message, char *key, char *encrypted) {
    int length = strlen(message);
    for (int i = 0; i < length; i++) {
        char ch = message[i];
        if (isalpha(ch)) {
            ch = (char)(ch + ((key[i % strlen(key)] - 'a' + 26) % 26));
        }
        encrypted[i] = ch;
    }
    encrypted[length] = '\0';
}

// Function to decrypt the message using a key
void decrypt(char *encrypted, char *key, char *message) {
    int length = strlen(encrypted);
    for (int i = 0; i < length; i++) {
        char ch = encrypted[i];
        if (isalpha(ch)) {
            ch = (char)(ch - ((key[i % strlen(key)] - 'a' + 26) % 26) + 'a');
        }
        message[i] = ch;
    }
    message[length] = '\0';
}

int main() {
    srand(time(NULL));
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted[MAX_ENCRYPTED_LENGTH];

    // Get message from user
    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Generate key of same length as message
    generate_key(key, strlen(message));

    // Encrypt message
    encrypt(message, key, encrypted);

    // Print encrypted message
    printf("Encrypted message: %s\n", encrypted);

    // Decrypt message
    decrypt(encrypted, key, message);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}