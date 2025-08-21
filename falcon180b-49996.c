//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 1024

// Function to generate a random key
void generate_key(char* key) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_SIZE] = '\0';
}

// Function to encrypt the message
void encrypt(char* message, char* key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = message[i] + 'A' - 'a';
            message[i] = message[i] + key[j] - 'A';
            j = (j + 1) % MAX_KEY_SIZE;
        }
    }
}

// Function to decrypt the message
void decrypt(char* message, char* key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = message[i] - key[j] + 'A' - 'a';
            j = (j + 1) % MAX_KEY_SIZE;
        }
    }
}

// Function to display the encrypted message
void display_encrypted_message(char* message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            printf("%c", toupper(message[i]));
        } else {
            printf("%c", message[i]);
        }
    }
    printf("\n");
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];

    // Get message from user
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Generate random key
    generate_key(key);

    // Encrypt message
    encrypt(message, key);

    // Display encrypted message
    printf("Encrypted message: ");
    display_encrypted_message(message);

    // Decrypt message
    decrypt(message, key);

    // Display decrypted message
    printf("Decrypted message: ");
    display_encrypted_message(message);

    return 0;
}