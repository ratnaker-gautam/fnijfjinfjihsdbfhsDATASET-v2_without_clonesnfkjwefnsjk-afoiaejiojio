//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert a string to uppercase
void strtoupper(char *str) {
    int i = 0;
    while (str[i]) {
        str[i] = toupper(str[i]);
        i++;
    }
}

// Function to generate a random key
void generate_key(char *key, int key_size) {
    int i;
    for (i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_size] = '\0';
}

// Function to encrypt a message using the key
void encrypt(char *message, char *key, char *ciphertext) {
    int i, j;
    for (i = 0, j = 0; message[i]; i++, j++) {
        if (isalpha(message[i])) {
            ciphertext[j] = (message[i] - 'A' + (key[j % strlen(key)] - 'A')) % 26 + 'A';
        } else {
            ciphertext[j] = message[i];
        }
    }
    ciphertext[j] = '\0';
}

// Function to decrypt a message using the key
void decrypt(char *ciphertext, char *key, char *message) {
    int i, j;
    for (i = 0, j = 0; ciphertext[i]; i++, j++) {
        if (isalpha(ciphertext[i])) {
            message[j] = (ciphertext[i] - 'A' - (key[j % strlen(key)] - 'A') + 26) % 26 + 'A';
        } else {
            message[j] = ciphertext[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[1000], key[1000];
    char ciphertext[1000];

    // Generate a random key
    generate_key(key, strlen(message));

    // Encrypt the message using the key
    encrypt(message, key, ciphertext);

    // Decrypt the message using the key
    decrypt(ciphertext, key, message);

    // Print the original and encrypted message
    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", ciphertext);

    return 0;
}