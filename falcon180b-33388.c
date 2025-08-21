//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_KEY_LENGTH 128
#define MAX_MESSAGE_LENGTH 512

// Function prototypes
void generate_key(char *key, int key_length);
int encrypt_message(char *message, char *key, char *ciphertext);
int decrypt_message(char *ciphertext, char *key, char *message);

int main() {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char ciphertext[MAX_MESSAGE_LENGTH];
    int key_length, message_length;

    // Generate key
    generate_key(key, MAX_KEY_LENGTH);

    // Get message from user
    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message_length = strlen(message);

    // Encrypt message
    int ciphertext_length = encrypt_message(message, key, ciphertext);

    // Decrypt message
    decrypt_message(ciphertext, key, message);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

// Function to generate a random key
void generate_key(char *key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_length] = '\0';
}

// Function to encrypt a message using a key
int encrypt_message(char *message, char *key, char *ciphertext) {
    int message_length = strlen(message);
    int ciphertext_length = 0;

    // Encrypt message
    for (int i = 0; i < message_length; i++) {
        ciphertext[i] = message[i] ^ key[i % strlen(key)];
        ciphertext_length++;
    }

    ciphertext[ciphertext_length] = '\0';

    return ciphertext_length;
}

// Function to decrypt a message using a key
int decrypt_message(char *ciphertext, char *key, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int message_length = ciphertext_length;

    // Decrypt message
    for (int i = 0; i < ciphertext_length; i++) {
        message[i] = ciphertext[i] ^ key[i % strlen(key)];
    }

    message[ciphertext_length] = '\0';

    return message_length;
}