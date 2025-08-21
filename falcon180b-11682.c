//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_KEY_SIZE 100
#define MAX_BLOCK_SIZE 1000

// Generate a random key of size'size'
void generate_key(char* key, int size) {
    for(int i=0; i<size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size] = '\0';
}

// Encrypt a message using the key
void encrypt(char* message, char* key) {
    int message_size = strlen(message);
    int key_size = strlen(key);
    char encrypted_message[message_size];

    // Apply the key to the message
    for(int i=0; i<message_size; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_size];
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);
}

// Decrypt an encrypted message using the key
void decrypt(char* encrypted_message, char* key) {
    int message_size = strlen(encrypted_message);
    int key_size = strlen(key);
    char decrypted_message[message_size];

    // Apply the key to the encrypted message
    for(int i=0; i<message_size; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % key_size];
    }

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    // Generate a random key
    char key[MAX_KEY_SIZE];
    generate_key(key, 10);

    // Encrypt a message
    char message[MAX_BLOCK_SIZE];
    sprintf(message, "This is a secret message. Keep it safe!");
    encrypt(message, key);

    // Decrypt the encrypted message
    char encrypted_message[MAX_BLOCK_SIZE];
    strcpy(encrypted_message, message);
    decrypt(encrypted_message, key);

    return 0;
}