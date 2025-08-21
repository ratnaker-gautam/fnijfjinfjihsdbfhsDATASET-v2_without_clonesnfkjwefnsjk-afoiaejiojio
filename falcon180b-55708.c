//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

// Function to convert a character to its ASCII value
int char_to_ascii(char c) {
    return (int)c;
}

// Function to convert an ASCII value to a character
char ascii_to_char(int ascii) {
    return (char)ascii;
}

// Function to generate a random key
void generate_key(char key[KEY_LENGTH]) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

// Function to encrypt a message using the Vigenere cipher
void vigenere_encrypt(char message[100], char key[KEY_LENGTH]) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (char)(((int)toupper(message[i]) - 65 + (int)toupper(key[i % KEY_LENGTH]) - 65) % 26 + 65);
        }
    }
}

// Function to decrypt a message using the Vigenere cipher
void vigenere_decrypt(char message[100], char key[KEY_LENGTH]) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = (char)(((int)toupper(message[i]) - 65 - (int)toupper(key[i % KEY_LENGTH]) - 65 + 26) % 26 + 65);
        }
    }
}

int main() {
    char message[100];
    char key[KEY_LENGTH];

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter a message to encrypt: ");
    fgets(message, 100, stdin);

    // Encrypt the message
    vigenere_encrypt(message, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    vigenere_decrypt(message, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}