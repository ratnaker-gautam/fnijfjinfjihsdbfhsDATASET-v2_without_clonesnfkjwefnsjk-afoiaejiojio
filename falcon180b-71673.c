//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 64
#define MAX_DATA_LEN 1024

// Function to generate a random key
void generate_key(char *key, int key_len) {
    for (int i = 0; i < key_len; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_len] = '\0';
}

// Function to encrypt data using the key
void encrypt(char *data, char *key, int key_len) {
    for (int i = 0; i < strlen(data); i++) {
        data[i] = data[i] + key[i % key_len];
    }
}

// Function to decrypt data using the key
void decrypt(char *data, char *key, int key_len) {
    for (int i = 0; i < strlen(data); i++) {
        data[i] = data[i] - key[i % key_len];
    }
}

int main() {
    char data[MAX_DATA_LEN];
    char key[MAX_KEY_LEN];

    // Generate a random key
    generate_key(key, MAX_KEY_LEN);

    // Get data from user
    printf("Enter data to encrypt: ");
    fgets(data, MAX_DATA_LEN, stdin);

    // Encrypt data using the key
    encrypt(data, key, MAX_KEY_LEN);

    // Print encrypted data
    printf("Encrypted data: %s\n", data);

    // Decrypt data using the key
    decrypt(data, key, MAX_KEY_LEN);

    // Print decrypted data
    printf("Decrypted data: %s\n", data);

    return 0;
}