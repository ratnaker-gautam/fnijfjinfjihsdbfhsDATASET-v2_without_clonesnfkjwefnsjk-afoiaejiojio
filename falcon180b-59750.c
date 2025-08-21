//Falcon-180B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to generate random key
void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH] = '\0';
}

// Function to encrypt message using key
void encrypt_message(char *key, char *message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
            if (isalpha(message[i])) {
                message[i] = (message[i] - 'A' + (int)key[j % MAX_KEY_LENGTH]) % 26 + 'A';
                j++;
            }
        }
    }
}

// Function to decrypt message using key
void decrypt_message(char *key, char *message) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
            if (isalpha(message[i])) {
                message[i] = (message[i] - 'A' - (int)key[j % MAX_KEY_LENGTH] + 26) % 26 + 'A';
                j++;
            }
        }
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char key[MAX_KEY_LENGTH];
    int choice;

    // Get message from user
    printf("Enter message to encrypt/decrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    // Generate random key
    generate_key(key);

    // Ask user for choice of operation
    printf("Enter 1 to encrypt message or 2 to decrypt message: ");
    scanf("%d", &choice);

    // Perform operation based on user choice
    if (choice == 1) {
        encrypt_message(key, message);
        printf("Encrypted message: %s\n", message);
    } else if (choice == 2) {
        decrypt_message(key, message);
        printf("Decrypted message: %s\n", message);
    } else {
        printf("Invalid choice!\n");
    }

    return 0;
}