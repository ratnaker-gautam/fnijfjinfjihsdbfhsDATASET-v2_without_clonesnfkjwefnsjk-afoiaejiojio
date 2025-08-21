//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define KEY_LENGTH 16
#define BLOCK_LENGTH 8
#define ROUNDS 10

// Function to generate a random key
void generate_key(char key[KEY_LENGTH]) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

// Function to encrypt a message using the key
void encrypt(char message[BLOCK_LENGTH], char key[KEY_LENGTH], char encrypted_message[BLOCK_LENGTH]) {
    int j = 0;
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        encrypted_message[i] = message[i] + key[j];
        j++;
        if (j == KEY_LENGTH) {
            j = 0;
        }
    }
}

// Function to decrypt an encrypted message using the key
void decrypt(char encrypted_message[BLOCK_LENGTH], char key[KEY_LENGTH], char decrypted_message[BLOCK_LENGTH]) {
    int j = 0;
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        decrypted_message[i] = encrypted_message[i] - key[j];
        j++;
        if (j == KEY_LENGTH) {
            j = 0;
        }
    }
}

// Function to generate a random message
void generate_message(char message[BLOCK_LENGTH]) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        message[i] = rand() % 26 + 'A';
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random key
    char key[KEY_LENGTH];
    generate_key(key);

    // Generate a random message
    char message[BLOCK_LENGTH];
    generate_message(message);

    // Encrypt the message
    char encrypted_message[BLOCK_LENGTH];
    encrypt(message, key, encrypted_message);

    // Decrypt the message
    char decrypted_message[BLOCK_LENGTH];
    decrypt(encrypted_message, key, decrypted_message);

    // Print the results
    printf("Key: %s\n", key);
    printf("Message: %s\n", message);
    printf("Encrypted message: %s\n", encrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}