//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 64
#define MAX_DATA_LENGTH 1024

// Function to generate a random key
void generate_key(char* key, int key_length) {
    srand(time(NULL));
    for (int i = 0; i < key_length; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[key_length] = '\0';
}

// Function to encrypt data using the Caesar cipher
void caesar_encrypt(char* data, char* key, int key_length) {
    for (int i = 0; i < strlen(data); i++) {
        char c = tolower(data[i]);
        if (isalpha(c)) {
            int shift = (int)key[i % key_length] - 'a';
            c = (char)(((int)c - 'a' + shift) % 26 + 'a');
            data[i] = c;
        }
    }
}

// Function to decrypt data using the Caesar cipher
void caesar_decrypt(char* data, char* key, int key_length) {
    for (int i = 0; i < strlen(data); i++) {
        char c = tolower(data[i]);
        if (isalpha(c)) {
            int shift = (int)key[i % key_length] - 'a';
            c = (char)(((int)c - 'a' - shift + 26) % 26 + 'a');
            data[i] = c;
        }
    }
}

int main() {
    char key[MAX_KEY_LENGTH];
    generate_key(key, MAX_KEY_LENGTH);
    printf("Key: %s\n", key);

    char data[MAX_DATA_LENGTH];
    printf("Enter data to encrypt: ");
    fgets(data, MAX_DATA_LENGTH, stdin);

    caesar_encrypt(data, key, MAX_KEY_LENGTH);
    printf("Encrypted data: %s\n", data);

    caesar_decrypt(data, key, MAX_KEY_LENGTH);
    printf("Decrypted data: %s\n", data);

    return 0;
}