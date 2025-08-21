//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEY_LENGTH 32

// Function to encrypt a message using a Caesar Cipher
void encrypt(char *message, int key) {
    int i, j;
    char c;

    for (i = 0; i < strlen(message); i++) {
        c = message[i];
        if (c >= 'A' && c <= 'Z') {
            c = (c + key) % 26;
        } else if (c >= 'a' && c <= 'z') {
            c = (c + key) % 26;
        } else if (c >= '0' && c <= '9') {
            c = (c + key) % 10;
        }
        message[i] = c;
    }
}

// Function to decrypt a message using a Caesar Cipher
void decrypt(char *message, int key) {
    int i, j;
    char c;

    for (i = 0; i < strlen(message); i++) {
        c = message[i];
        if (c >= 'A' && c <= 'Z') {
            c = (c - key) % 26;
        } else if (c >= 'a' && c <= 'z') {
            c = (c - key) % 26;
        } else if (c >= '0' && c <= '9') {
            c = (c - key) % 10;
        }
        message[i] = c;
    }
}

int main() {
    char message[] = "This is a secret message";
    int key = 3; // key for encryption

    // Encrypt the message
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}