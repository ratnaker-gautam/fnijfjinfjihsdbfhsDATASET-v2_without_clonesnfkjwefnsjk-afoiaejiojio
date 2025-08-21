//Falcon-180B DATASET v1.0 Category: Encryption ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

// Function to generate a random key
void generate_key(char key[MAX_KEY_LENGTH]) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char message[MAX_MESSAGE_LENGTH], char key[MAX_KEY_LENGTH]) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' + (key[j] - 'a')) % 26 + 'a';
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

// Function to decrypt the message using the key
void decrypt(char message[MAX_MESSAGE_LENGTH], char key[MAX_KEY_LENGTH]) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'a' - (key[j] - 'a') + 26) % 26 + 'a';
            j = (j + 1) % MAX_KEY_LENGTH;
        }
    }
}

int main() {
    srand(time(NULL));
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get the message from the user
    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Generate a random key
    generate_key(key);

    // Encrypt the message
    printf("Encrypted message: ");
    encrypt(message, key);
    printf("%s\n", message);

    // Decrypt the message
    printf("Decrypted message: ");
    decrypt(message, key);
    printf("%s\n", message);

    return 0;
}