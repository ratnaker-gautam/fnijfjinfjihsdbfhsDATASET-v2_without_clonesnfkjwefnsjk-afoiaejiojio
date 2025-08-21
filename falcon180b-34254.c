//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000
#define KEY_LENGTH 10
#define ALPHABET_SIZE 26

// Function to encrypt the message using Caesar cipher
void encrypt(char message[], int key) {
    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            char letter = toupper(message[i]);
            int letter_index = letter - 'A';
            int new_letter_index = (letter_index + key) % ALPHABET_SIZE;
            if (isupper(message[i])) {
                message[i] = 'A' + new_letter_index;
            } else {
                message[i] = 'a' + new_letter_index;
            }
        }
        i++;
    }
}

// Function to decrypt the message using Caesar cipher
void decrypt(char message[], int key) {
    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            char letter = toupper(message[i]);
            int letter_index = letter - 'A';
            int new_letter_index = (letter_index - key + ALPHABET_SIZE) % ALPHABET_SIZE;
            if (isupper(message[i])) {
                message[i] = 'A' + new_letter_index;
            } else {
                message[i] = 'a' + new_letter_index;
            }
        }
        i++;
    }
}

// Function to generate a random key
void generate_key(char key[], int length) {
    int i = 0;
    while (i < length) {
        int random_index = rand() % ALPHABET_SIZE;
        key[i] = 'A' + random_index;
        i++;
    }
    key[length] = '\0';
}

int main() {
    char message[MAX_LENGTH];
    char key[KEY_LENGTH];
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_LENGTH, stdin);
    printf("Enter the key: ");
    fgets(key, KEY_LENGTH, stdin);

    // Remove newline character from the input
    message[strcspn(message, "\n")] = '\0';
    key[strcspn(key, "\n")] = '\0';

    // Encrypt the message
    encrypt(message, atoi(key));
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, atoi(key));
    printf("Decrypted message: %s\n", message);

    return 0;
}