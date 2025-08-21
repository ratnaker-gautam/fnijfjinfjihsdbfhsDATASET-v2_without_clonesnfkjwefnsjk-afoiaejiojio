//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

// Function to generate a random key
void generate_key(unsigned char *key) {
    unsigned int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a message using a key
void encrypt(unsigned char *message, unsigned char *key) {
    unsigned int i, j;
    unsigned char temp;
    for (i = 0, j = 0; i < strlen(message); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        for (int k = 0; k < BLOCK_SIZE && i + k < strlen(message); k++) {
            temp = message[i + k];
            temp ^= key[j + k];
            message[i + k] = temp;
        }
    }
}

// Function to decrypt a message using a key
void decrypt(unsigned char *message, unsigned char *key) {
    unsigned int i, j;
    unsigned char temp;
    for (i = 0, j = 0; i < strlen(message); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        for (int k = 0; k < BLOCK_SIZE && i + k < strlen(message); k++) {
            temp = message[i + k];
            temp ^= key[j + k];
            message[i + k] = temp;
        }
    }
}

// Function to display the current date and time
void display_date_and_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    printf("Current date and time: %s", asctime(t));
}

// Main function
int main() {
    unsigned char message[100];
    unsigned char key[KEY_SIZE];

    // Generate a random key
    generate_key(key);

    // Prompt the user to enter a message
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    // Encrypt the message using the key
    encrypt(message, key);

    // Display the encrypted message and the key
    printf("\nEncrypted message: %s\n", message);
    printf("Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%d ", key[i]);
    }
    printf("\n");

    // Decrypt the message using the key
    decrypt(message, key);

    // Display the decrypted message
    printf("\nDecrypted message: %s\n", message);

    // Display the current date and time
    display_date_and_time();

    return 0;
}