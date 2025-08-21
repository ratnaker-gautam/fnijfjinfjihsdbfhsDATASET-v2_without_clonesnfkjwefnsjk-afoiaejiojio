//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 1024
#define MAX_DATA_SIZE (1024 * 1024)

typedef struct {
    char key[MAX_KEY_SIZE];
    char data[MAX_DATA_SIZE];
    int data_size;
} message_t;

void encrypt(message_t* message, char* key) {
    int key_size = strlen(key);
    int data_size = message->data_size;
    char* data = message->data;

    for (int i = 0; i < data_size; i++) {
        data[i] ^= key[i % key_size];
    }
}

void decrypt(message_t* message, char* key) {
    int key_size = strlen(key);
    int data_size = message->data_size;
    char* data = message->data;

    for (int i = 0; i < data_size; i++) {
        data[i] ^= key[i % key_size];
    }
}

void generate_key(char* key) {
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

int main() {
    message_t message;
    char key[MAX_KEY_SIZE];

    generate_key(key);

    printf("Enter message to encrypt:\n");
    fgets(message.data, MAX_DATA_SIZE, stdin);
    message.data_size = strlen(message.data);

    encrypt(&message, key);

    printf("Encrypted message:\n%s\n", message.data);

    decrypt(&message, key);

    printf("Decrypted message:\n%s\n", message.data);

    return 0;
}