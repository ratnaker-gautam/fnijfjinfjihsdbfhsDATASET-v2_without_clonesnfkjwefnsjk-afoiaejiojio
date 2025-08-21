//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16 // 128 bits
#define BLOCK_SIZE 8 // 64 bits

// Function to generate a random key
void generate_key(unsigned char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt the message using the key
void encrypt(unsigned char *message, unsigned char *key, unsigned char *ciphertext) {
    int i, j;
    unsigned char temp;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalnum(message[i])) {
            temp = message[i] ^ key[j];
            ciphertext[i] = temp;
            j = (j + 1) % KEY_SIZE;
        } else {
            ciphertext[i] = message[i];
        }
    }
}

// Function to decrypt the message using the key
void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *message) {
    int i, j;
    unsigned char temp;
    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalnum(ciphertext[i])) {
            temp = ciphertext[i] ^ key[j];
            message[i] = temp;
            j = (j + 1) % KEY_SIZE;
        } else {
            message[i] = ciphertext[i];
        }
    }
}

// Function to print the message in a formatted way
void print_message(unsigned char *message) {
    int i, j;
    for (i = 0; i < strlen(message); i += 2) {
        printf("%02X ", message[i]);
    }
    printf("\n");
}

int main() {
    unsigned char message[100], key[KEY_SIZE], ciphertext[100];
    int choice;

    // Generate a random key
    generate_key(key);

    // Get the message from the user
    printf("Enter the message to encrypt: ");
    fgets(message, 100, stdin);

    // Encrypt the message using the key
    encrypt(message, key, ciphertext);

    // Print the encrypted message
    printf("Encrypted message: ");
    print_message(ciphertext);

    // Decrypt the message using the key
    decrypt(ciphertext, key, message);

    // Print the decrypted message
    printf("Decrypted message: ");
    print_message(message);

    printf("\n");
    return 0;
}