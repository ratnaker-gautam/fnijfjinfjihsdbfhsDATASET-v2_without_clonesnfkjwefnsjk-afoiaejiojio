//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char message[MAX_MESSAGE_SIZE];
    int message_size;
} crypt_data;

void generate_key(char* key, int size) {
    for (int i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size] = '\0';
}

void encrypt(crypt_data* data) {
    for (int i = 0; i < data->message_size; i++) {
        data->message[i] = toupper(data->message[i]);
        if (data->message[i] >= 'A' && data->message[i] <= 'Z') {
            data->message[i] = (data->message[i] - 'A' + data->key[i % data->key_size]) % 26 + 'A';
        }
    }
}

void decrypt(crypt_data* data) {
    for (int i = 0; i < data->message_size; i++) {
        data->message[i] = toupper(data->message[i]);
        if (data->message[i] >= 'A' && data->message[i] <= 'Z') {
            data->message[i] = (data->message[i] - 'A' - data->key[i % data->key_size] + 26) % 26 + 'A';
        }
    }
}

int main() {
    crypt_data data;
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    data.message_size = strlen(message);
    data.key_size = 0;

    generate_key(key, MAX_KEY_SIZE);

    printf("Encrypting message with key: %s\n", key);
    encrypt(&data);
    printf("Encrypted message: %s\n", data.message);

    printf("Enter the key to decrypt the message: ");
    fgets(key, MAX_KEY_SIZE, stdin);
    data.key_size = strlen(key);

    printf("Decrypting message with key: %s\n", key);
    decrypt(&data);
    printf("Decrypted message: %s\n", data.message);

    return 0;
}