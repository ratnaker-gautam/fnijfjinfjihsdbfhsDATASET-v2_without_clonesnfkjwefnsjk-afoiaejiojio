//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_KEY_LENGTH 64
#define MAX_DATA_LENGTH 1024

// Function to generate a random key of specified length
void generate_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

// Function to encrypt data using the key
void encrypt(char* data, char* key) {
    int data_length = strlen(data);
    int key_length = strlen(key);

    for (int i = 0; i < data_length; i++) {
        data[i] = toupper(data[i]);
    }

    for (int i = 0; i < data_length; i++) {
        data[i] = (data[i] + key[i % key_length]) % 26 + 'a';
    }
}

// Function to decrypt data using the key
void decrypt(char* data, char* key) {
    int data_length = strlen(data);
    int key_length = strlen(key);

    for (int i = 0; i < data_length; i++) {
        data[i] = toupper(data[i]);
    }

    for (int i = 0; i < data_length; i++) {
        data[i] = ((data[i] - key[i % key_length]) % 26 + 26) % 26 + 'a';
    }
}

int main() {
    // Generate key
    char key[MAX_KEY_LENGTH];
    generate_key(key, MAX_KEY_LENGTH);

    // Get data to encrypt/decrypt
    char data[MAX_DATA_LENGTH];
    printf("Enter data to encrypt/decrypt: ");
    scanf("%s", data);

    // Encrypt data
    encrypt(data, key);
    printf("Encrypted data: %s\n", data);

    // Decrypt data
    decrypt(data, key);
    printf("Decrypted data: %s\n", data);

    return 0;
}