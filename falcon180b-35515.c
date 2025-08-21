//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_DATA_LENGTH 1024

// Function prototypes
void generate_key(char *key);
void encrypt_data(char *data, char *key);
void decrypt_data(char *data, char *key);

int main() {
    char data[MAX_DATA_LENGTH];
    char key[MAX_KEY_LENGTH];

    // Get input data from user
    printf("Enter the data to be encrypted: ");
    fgets(data, MAX_DATA_LENGTH, stdin);
    data[strcspn(data, "\n")] = '\0';

    // Generate encryption key
    generate_key(key);

    // Encrypt the data
    encrypt_data(data, key);

    // Print the encrypted data
    printf("Encrypted data: %s\n", data);

    // Decrypt the data
    decrypt_data(data, key);

    // Print the decrypted data
    printf("Decrypted data: %s\n", data);

    return 0;
}

// Function to generate encryption key
void generate_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

// Function to encrypt data using the key
void encrypt_data(char *data, char *key) {
    int i;
    for (i = 0; i < strlen(data); i++) {
        data[i] = data[i] ^ key[i % MAX_KEY_LENGTH];
    }
}

// Function to decrypt data using the key
void decrypt_data(char *data, char *key) {
    int i;
    for (i = 0; i < strlen(data); i++) {
        data[i] = data[i] ^ key[i % MAX_KEY_LENGTH];
    }
}