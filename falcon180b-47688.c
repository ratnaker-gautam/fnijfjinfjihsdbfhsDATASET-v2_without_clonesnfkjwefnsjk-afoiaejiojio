//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 64
#define MAX_DATA_SIZE 1024

// Function to convert a string to uppercase
void str_toupper(char* str) {
    int i = 0;
    while(str[i]) {
        str[i] = toupper(str[i]);
        i++;
    }
}

// Function to generate a random key
void generate_key(char* key, int key_size) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int charset_size = strlen(charset);

    for(int i = 0; i < key_size; i++) {
        key[i] = charset[rand() % charset_size];
    }
}

// Function to encrypt data using a key
void encrypt_data(char* data, char* key, int key_size) {
    int data_size = strlen(data);
    char encrypted_data[MAX_DATA_SIZE];
    int encrypted_data_size = 0;

    for(int i = 0; i < data_size; i++) {
        char c = tolower(data[i]);

        if(isalpha(c)) {
            char k = tolower(key[i % key_size]);
            char e = 'A' + ((c - 'a' + k - 'a') % 26);

            encrypted_data[encrypted_data_size++] = e;
        } else {
            encrypted_data[encrypted_data_size++] = c;
        }
    }

    encrypted_data[encrypted_data_size] = '\0';
    strcpy(data, encrypted_data);
}

// Function to decrypt data using a key
void decrypt_data(char* data, char* key, int key_size) {
    int data_size = strlen(data);
    char decrypted_data[MAX_DATA_SIZE];
    int decrypted_data_size = 0;

    for(int i = 0; i < data_size; i++) {
        char c = data[i];

        if(isalpha(c)) {
            char k = tolower(key[i % key_size]);
            char e = 'A' + (26 - (c - 'A' - k + 26) % 26);

            decrypted_data[decrypted_data_size++] = e;
        } else {
            decrypted_data[decrypted_data_size++] = c;
        }
    }

    decrypted_data[decrypted_data_size] = '\0';
    strcpy(data, decrypted_data);
}

int main() {
    char data[MAX_DATA_SIZE];
    char key[MAX_KEY_SIZE];

    // Get input data
    printf("Enter data to encrypt: ");
    fgets(data, MAX_DATA_SIZE, stdin);

    // Convert input data to uppercase
    str_toupper(data);

    // Generate a random key
    generate_key(key, strlen(data));

    // Encrypt data using the key
    encrypt_data(data, key, strlen(key));

    // Print encrypted data
    printf("Encrypted data: %s\n", data);

    // Decrypt data using the key
    decrypt_data(data, key, strlen(key));

    // Print decrypted data
    printf("Decrypted data: %s\n", data);

    return 0;
}