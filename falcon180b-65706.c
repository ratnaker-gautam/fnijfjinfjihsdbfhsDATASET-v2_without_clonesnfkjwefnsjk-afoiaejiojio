//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the encryption key
#define KEY "super_secret_key"

// Function to encrypt the message
void encrypt(char* message) {
    int i, j, k;
    int key_length = strlen(KEY);

    // Loop through each character in the message
    for (i = 0; message[i]!= '\0'; i++) {
        char c = message[i];

        // Convert the character to uppercase
        if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        }

        // Encrypt the character using the key
        int key_index = i % key_length;
        int shift_amount = KEY[key_index] - 'a';
        c = (c + shift_amount) % 26 + 'a';

        // Add the encrypted character to the output
        printf("%c", c);
    }
}

// Function to decrypt the message
void decrypt(char* message) {
    int i, j, k;
    int key_length = strlen(KEY);

    // Loop through each character in the message
    for (i = 0; message[i]!= '\0'; i++) {
        char c = message[i];

        // Convert the character to uppercase
        if (c >= 'A' && c <= 'Z') {
            c -= 'A' - 'a';
        }

        // Decrypt the character using the key
        int key_index = i % key_length;
        int shift_amount = KEY[key_index] - 'a';
        c = (c - shift_amount + 26) % 26 + 'a';

        // Add the decrypted character to the output
        printf("%c", c);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Generate a random message
    char message[100];
    for (int i = 0; i < strlen(message); i++) {
        message[i] = rand() % 26 + 'a';
    }

    // Encrypt the message
    printf("Encrypted message: ");
    encrypt(message);
    printf("\n");

    // Decrypt the message
    printf("Decrypted message: ");
    decrypt(message);
    printf("\n");

    return 0;
}