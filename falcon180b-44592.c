//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_DATA_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char data[MAX_DATA_SIZE];
} EncryptionData;

void generateRandomKey(char *key) {
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

void generateRandomData(char *data) {
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = rand() % 26 + 'a';
    }
    data[MAX_DATA_SIZE - 1] = '\0';
}

void encrypt(EncryptionData *data) {
    for (int i = 0; i < strlen(data->key); i++) {
        data->data[i] = data->data[i] + data->key[i] - 'a';
    }
}

void decrypt(EncryptionData *data) {
    for (int i = 0; i < strlen(data->data); i++) {
        data->data[i] = data->data[i] - data->key[i] + 'a';
    }
}

int main() {
    srand(time(NULL));

    EncryptionData data;
    generateRandomKey(data.key);
    generateRandomData(data.data);

    printf("Key: %s\n", data.key);
    printf("Data: %s\n", data.data);

    encrypt(&data);
    printf("Encrypted Data: %s\n", data.data);

    decrypt(&data);
    printf("Decrypted Data: %s\n", data.data);

    return 0;
}