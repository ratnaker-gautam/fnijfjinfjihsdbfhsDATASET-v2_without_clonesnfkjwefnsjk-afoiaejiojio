//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 256
#define MAX_DATA_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char data[MAX_DATA_LENGTH];
    int data_length;
} CipherContext;

void GenerateRandomKey(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[length] = '\0';
}

void Encrypt(CipherContext* cipher, char* key) {
    for (int i = 0; i < cipher->data_length; i++) {
        cipher->data[i] = cipher->data[i] ^ key[i % strlen(key)];
    }
}

void Decrypt(CipherContext* cipher, char* key) {
    for (int i = 0; i < cipher->data_length; i++) {
        cipher->data[i] = cipher->data[i] ^ key[i % strlen(key)];
    }
}

int main() {
    CipherContext cipher;
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
    int key_length, data_length;

    // Generate random key
    GenerateRandomKey(key, MAX_KEY_LENGTH);
    key_length = strlen(key);

    // Get input data
    printf("Enter data to encrypt: ");
    scanf("%[^\n]", data);
    data_length = strlen(data);

    // Encrypt data
    cipher.key_length = key_length;
    cipher.data_length = data_length;
    strcpy(cipher.key, key);
    strcpy(cipher.data, data);
    Encrypt(&cipher, key);

    // Print encrypted data
    printf("Encrypted data: %s\n", cipher.data);

    // Decrypt data
    Decrypt(&cipher, key);

    // Print decrypted data
    printf("Decrypted data: %s\n", cipher.data);

    return 0;
}