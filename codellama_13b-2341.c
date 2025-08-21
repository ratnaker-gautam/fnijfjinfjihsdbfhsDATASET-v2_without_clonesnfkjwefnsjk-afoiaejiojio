//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: Claude Shannon
/*
 * C Encryption Example Program
 * Inspired by Claude Shannon's work on Information Theory
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define KEY_LENGTH 10
#define MAX_MESSAGE_LENGTH 100

// Function to generate a random key
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = (char)rand() % 256;
    }
}

// Function to encrypt a message
void encrypt(char* message, char* key, char* encrypted_message) {
    int key_index = 0;
    for (int i = 0; i < strlen(message); i++) {
        encrypted_message[i] = message[i] ^ key[key_index];
        key_index = (key_index + 1) % KEY_LENGTH;
    }
}

// Function to decrypt an encrypted message
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    int key_index = 0;
    for (int i = 0; i < strlen(encrypted_message); i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[key_index];
        key_index = (key_index + 1) % KEY_LENGTH;
    }
}

int main() {
    char key[KEY_LENGTH];
    generate_key(key, KEY_LENGTH);

    char message[MAX_MESSAGE_LENGTH] = "Hello, world!";
    char encrypted_message[MAX_MESSAGE_LENGTH];
    encrypt(message, key, encrypted_message);

    printf("Encrypted message: %s\n", encrypted_message);

    char decrypted_message[MAX_MESSAGE_LENGTH];
    decrypt(encrypted_message, key, decrypted_message);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}