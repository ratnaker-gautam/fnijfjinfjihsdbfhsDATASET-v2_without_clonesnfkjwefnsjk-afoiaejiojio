//Code Llama-13B DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
/*
 * Cryptography Implementation in C - Surrealist Style
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to encrypt the message
void encrypt(char *msg, int key) {
    int i, len = strlen(msg);
    for (i = 0; i < len; i++) {
        msg[i] = msg[i] + key;
    }
}

// Function to decrypt the message
void decrypt(char *msg, int key) {
    int i, len = strlen(msg);
    for (i = 0; i < len; i++) {
        msg[i] = msg[i] - key;
    }
}

// Function to generate a random key
int generate_key() {
    return rand() % 26;
}

int main() {
    char msg[100];
    int key;

    // Get the message to be encrypted
    printf("Enter the message: ");
    fgets(msg, 100, stdin);

    // Generate a random key
    key = generate_key();

    // Encrypt the message
    encrypt(msg, key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", msg);

    // Decrypt the message
    decrypt(msg, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", msg);

    return 0;
}