//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1024

// Function to generate a random key
void generate_key(char *key, int key_size) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}\\|;:'\",.<>/?";
    int i;
    for (i = 0; i < key_size; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

// Function to encrypt the message using the key
void encrypt(char *message, char *key, char *ciphertext, int key_size) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message); i++, j++) {
        if (j == key_size) {
            j = 0;
        }
        ciphertext[i] = message[i] ^ key[j];
    }
}

// Function to decrypt the ciphertext using the key
void decrypt(char *ciphertext, char *key, char *message, int key_size) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(ciphertext); i++, j++) {
        if (j == key_size) {
            j = 0;
        }
        message[i] = ciphertext[i] ^ key[j];
    }
}

// Function to get the user input for the message
void get_message(char *message, int message_size) {
    printf("Enter the message: ");
    fgets(message, message_size, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character
}

// Function to get the user input for the key
void get_key(char *key, int key_size) {
    printf("Enter the key: ");
    fgets(key, key_size, stdin);
    key[strcspn(key, "\n")] = '\0'; // Remove newline character
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];
    char ciphertext[MAX_MESSAGE_SIZE];

    // Get the message from the user
    get_message(message, MAX_MESSAGE_SIZE);

    // Generate a random key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt the message using the key
    encrypt(message, key, ciphertext, MAX_KEY_SIZE);

    // Decrypt the ciphertext using the key
    decrypt(ciphertext, key, message, MAX_KEY_SIZE);

    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", ciphertext);
    printf("Decrypted message: %s\n", message);

    return 0;
}