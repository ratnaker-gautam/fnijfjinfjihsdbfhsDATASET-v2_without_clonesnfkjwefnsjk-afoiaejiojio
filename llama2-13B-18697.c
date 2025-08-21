//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Function to generate a random key
void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

// Function to encrypt a message
void encrypt(char *message, char *key) {
    int i, j, k;
    char temp;

    // Loop through each character in the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        // XOR the message character with the corresponding key character
        temp = message[i] ^ key[i % KEY_SIZE];

        // If the result is uppercase, convert it to lowercase
        if (temp >= 'A' && temp <= 'Z') {
            temp += 'a' - 'A';
        }

        // Store the encrypted character in the output message
        message[i] = temp;
    }
}

int main() {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];

    // Generate a random key
    generate_key(key);

    // Prompt the user for the message to encrypt
    printf("Enter a message to encrypt (max 256 characters): ");
    fgets(message, MESSAGE_SIZE, stdin);

    // Encrypt the message
    encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", message[i]);
    }
    printf("\n");

    return 0;
}