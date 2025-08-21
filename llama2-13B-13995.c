//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

typedef struct {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
} encryption_data_t;

void generate_key(encryption_data_t *data) {
    int i, j;
    for (i = 0; i < KEY_SIZE; i++) {
        data->key[i] = (char)rand() % 256;
        for (j = 0; j < i; j++) {
            data->key[i] = (data->key[i] + data->key[j]) % 256;
        }
    }
}

void encrypt(encryption_data_t *data) {
    int i, j;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            data->message[i] = (data->message[i] + data->key[j]) % 256;
        }
    }
}

void decrypt(encryption_data_t *data) {
    int i, j;
    for (i = 0; i < MESSAGE_SIZE; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            data->message[i] = (data->message[i] - data->key[j]) % 256;
        }
    }
}

int main() {
    encryption_data_t data;
    generate_key(&data);
    printf("Original message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", data.message[i]);
    }
    printf("\n");
    encrypt(&data);
    printf("Encrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", data.message[i]);
    }
    printf("\n");
    decrypt(&data);
    printf("Decrypted message: ");
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        printf("%c", data.message[i]);
    }
    printf("\n");
    return 0;
}