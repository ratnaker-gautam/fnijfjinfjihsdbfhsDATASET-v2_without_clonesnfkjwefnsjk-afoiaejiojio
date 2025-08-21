//Falcon-180B DATASET v1.0 Category: Encryption ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 256
#define MAX_DATA_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char data[MAX_DATA_SIZE];
    int data_size;
} EncryptionData;

void generate_key(EncryptionData *data) {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        data->key[i] = rand() % 256;
    }
    data->key_size = MAX_KEY_SIZE;
}

void generate_data(EncryptionData *data) {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_DATA_SIZE; i++) {
        data->data[i] = rand() % 256;
    }
    data->data_size = MAX_DATA_SIZE;
}

void encrypt(EncryptionData *data) {
    int i, j;
    for (i = 0, j = 0; i < data->data_size; i++) {
        data->data[i] ^= data->key[j];
        j++;
        if (j == data->key_size) {
            j = 0;
        }
    }
}

void decrypt(EncryptionData *data) {
    int i, j;
    for (i = 0, j = 0; i < data->data_size; i++) {
        data->data[i] ^= data->key[j];
        j++;
        if (j == data->key_size) {
            j = 0;
        }
    }
}

int main() {
    EncryptionData data;
    generate_key(&data);
    generate_data(&data);

    printf("Original data: ");
    for (int i = 0; i < data.data_size; i++) {
        printf("%d ", data.data[i]);
    }
    printf("\n");

    encrypt(&data);

    printf("Encrypted data: ");
    for (int i = 0; i < data.data_size; i++) {
        printf("%d ", data.data[i]);
    }
    printf("\n");

    decrypt(&data);

    printf("Decrypted data: ");
    for (int i = 0; i < data.data_size; i++) {
        printf("%d ", data.data[i]);
    }
    printf("\n");

    return 0;
}