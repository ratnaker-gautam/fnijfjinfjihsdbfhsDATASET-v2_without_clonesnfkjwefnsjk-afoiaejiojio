//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ENCRYPTION_KEY 0xDEADBEEF

void encrypt(char* message, int length) {
    // XOR the message with the encryption key
    for (int i = 0; i < length; i++) {
        message[i] ^= ENCRYPTION_KEY;
    }
}

void decrypt(char* message, int length) {
    // XOR the message with the encryption key
    for (int i = 0; i < length; i++) {
        message[i] ^= ENCRYPTION_KEY;
    }
}

int main() {
    // Get the user's message
    char message[100];
    printf("Enter a message: ");
    fgets(message, 100, stdin);

    // Get the length of the message
    int length = strlen(message);

    // Encrypt the message
    encrypt(message, length);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < length; i++) {
        printf("%c", message[i]);
    }
    printf("\n");

    // Decrypt the message
    decrypt(message, length);

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < length; i++) {
        printf("%c", message[i]);
    }
    printf("\n");

    return 0;
}