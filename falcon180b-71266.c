//Falcon-180B DATASET v1.0 Category: Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1000

// Function to encrypt the message
void encrypt(char* message, int key) {
    int i, j;
    char ch;
    for(i = 0; message[i]!= '\0'; i++) {
        ch = toupper(message[i]);
        if(isalpha(ch)) {
            if(isupper(ch)) {
                ch = (ch - 65 + key) % 26 + 65;
            }
            else {
                ch = (ch - 97 + key) % 26 + 97;
            }
            message[i] = ch;
        }
    }
}

// Function to decrypt the message
void decrypt(char* message, int key) {
    int i, j;
    char ch;
    for(i = 0; message[i]!= '\0'; i++) {
        ch = toupper(message[i]);
        if(isalpha(ch)) {
            if(isupper(ch)) {
                ch = (ch - 65 - key + 26) % 26 + 65;
            }
            else {
                ch = (ch - 97 - key + 26) % 26 + 97;
            }
            message[i] = ch;
        }
    }
}

// Function to generate a random key
int generateKey() {
    int key;
    srand(time(NULL));
    key = rand() % 26;
    return key;
}

int main() {
    char message[MAX_LENGTH], encryptedMessage[MAX_LENGTH], decryptedMessage[MAX_LENGTH];
    int key;

    // Get the message from the user
    printf("Enter the message: ");
    fgets(message, MAX_LENGTH, stdin);

    // Remove the newline character from the message
    message[strcspn(message, "\n")] = '\0';

    // Generate a random key
    key = generateKey();

    // Encrypt the message
    encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encryptedMessage);

    // Decrypt the message
    decrypt(encryptedMessage, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decryptedMessage);

    return 0;
}