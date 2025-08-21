//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_DATA_SIZE 1024

// Function to generate a random key
void generate_key(char *key, int key_size) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < key_size; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

// Function to encrypt data using the key
void encrypt_data(char *data, char *key, int data_size, int key_size) {
    for (int i = 0; i < data_size; i++) {
        data[i] ^= key[i % key_size];
    }
}

// Function to decrypt data using the key
void decrypt_data(char *data, char *key, int data_size, int key_size) {
    for (int i = 0; i < data_size; i++) {
        data[i] ^= key[i % key_size];
    }
}

// Function to print the encrypted and decrypted data
void print_data(char *data, int data_size) {
    for (int i = 0; i < data_size; i++) {
        printf("%c", data[i]);
    }
}

int main() {
    char data[MAX_DATA_SIZE] = "This is a secret message.";
    char key[MAX_KEY_SIZE];
    int data_size = strlen(data);
    int key_size = MAX_KEY_SIZE; // Use the maximum key size

    // Generate a random key
    generate_key(key, key_size);

    // Encrypt the data
    encrypt_data(data, key, data_size, key_size);

    // Print the encrypted data
    printf("Encrypted data: ");
    print_data(data, data_size);
    printf("\n");

    // Decrypt the data
    decrypt_data(data, key, data_size, key_size);

    // Print the decrypted data
    printf("Decrypted data: ");
    print_data(data, data_size);
    printf("\n");

    return 0;
}