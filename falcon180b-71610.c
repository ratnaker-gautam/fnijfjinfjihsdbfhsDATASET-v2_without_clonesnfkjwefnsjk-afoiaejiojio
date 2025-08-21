//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* message, char* key, int message_size, int key_size) {
    int i, j;
    for (i = 0, j = 0; i < message_size; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, message + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] ^= key[j % key_size];
        }
        strncpy(message + i, block, BLOCK_SIZE);
    }
}

void decrypt(char* message, char* key, int message_size, int key_size) {
    int i, j;
    for (i = 0, j = 0; i < message_size; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, message + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] ^= key[j % key_size];
        }
        strncpy(message + i, block, BLOCK_SIZE);
    }
}

int main() {
    srand(time(NULL));
    char message[100];
    char key[KEY_SIZE];
    int message_size;

    // Get message from user
    printf("Enter message: ");
    fgets(message, 100, stdin);
    message_size = strlen(message);

    // Generate encryption key
    generate_key(key, KEY_SIZE);

    // Encrypt message
    encrypt(message, key, message_size, KEY_SIZE);

    // Print encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt message
    decrypt(message, key, message_size, KEY_SIZE);

    // Print decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}