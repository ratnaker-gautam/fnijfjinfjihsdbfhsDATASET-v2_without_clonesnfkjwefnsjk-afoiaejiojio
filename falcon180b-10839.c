//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 16

// Function to generate a random key
void generate_key(char *key) {
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE] = '\0';
}

// Function to encrypt a message using the Caesar cipher
void encrypt(char *message, char *key) {
    int len = strlen(message);
    char encrypted_message[len + 1];
    memset(encrypted_message, 0, sizeof(encrypted_message));

    for (int i = 0; i < len; i++) {
        if (isalpha(message[i])) {
            char c = toupper(message[i]);
            int k = toupper(key[i % MAX_KEY_SIZE]) - 'A';
            c = (c - 'A' + k) % 26 + 'A';
            encrypted_message[i] = c;
        } else {
            encrypted_message[i] = message[i];
        }
    }

    printf("Encrypted message: %s\n", encrypted_message);
}

// Function to decrypt a message using the Caesar cipher
void decrypt(char *encrypted_message, char *key) {
    int len = strlen(encrypted_message);
    char decrypted_message[len + 1];
    memset(decrypted_message, 0, sizeof(decrypted_message));

    for (int i = 0; i < len; i++) {
        if (isalpha(encrypted_message[i])) {
            char c = toupper(encrypted_message[i]);
            int k = toupper(key[i % MAX_KEY_SIZE]) - 'A';
            c = (c - 'A' - k + 26) % 26 + 'A';
            decrypted_message[i] = c;
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[100], key[MAX_KEY_SIZE];
    generate_key(key);
    printf("Enter a message to encrypt: ");
    scanf("%s", message);
    encrypt(message, key);
    decrypt(message, key);
    return 0;
}