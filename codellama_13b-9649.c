//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function to generate a random number between 0 and 25
int get_random_number() {
    return rand() % 26;
}

// Function to encrypt a message using the Caesar cipher
void encrypt(char* message, int key) {
    int i, j;
    for (i = 0, j = 0; message[i] != '\0'; i++, j++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[j] = (((message[i] - 'A') + key) % 26) + 'A';
            } else {
                message[j] = (((message[i] - 'a') + key) % 26) + 'a';
            }
        } else {
            message[j] = message[i];
        }
    }
    message[j] = '\0';
}

// Function to decrypt a message using the Caesar cipher
void decrypt(char* message, int key) {
    int i, j;
    for (i = 0, j = 0; message[i] != '\0'; i++, j++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[j] = (((message[i] - 'A') - key) % 26) + 'A';
            } else {
                message[j] = (((message[i] - 'a') - key) % 26) + 'a';
            }
        } else {
            message[j] = message[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[100] = "Hello, World!";
    int key = get_random_number();
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}