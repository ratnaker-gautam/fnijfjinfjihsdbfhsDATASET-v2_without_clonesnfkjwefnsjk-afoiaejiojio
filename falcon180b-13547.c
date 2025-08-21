//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 16
#define MAX_DATA_SIZE 100
#define MAX_ROUNDS 1000

struct Key {
    char data[MAX_KEY_SIZE];
    int size;
};

struct Data {
    char data[MAX_DATA_SIZE];
    int size;
};

void generate_key(struct Key* key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key->data[i] = rand() % 26 + 'a';
    }
    key->size = MAX_KEY_SIZE;
}

void generate_data(struct Data* data) {
    srand(time(NULL));
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        data->data[i] = rand() % 26 + 'a';
    }
    data->size = MAX_DATA_SIZE;
}

void encrypt(struct Key* key, struct Data* data) {
    for (int i = 0; i < data->size; i++) {
        int key_index = (i % key->size) % MAX_ROUNDS;
        data->data[i] = toupper(data->data[i]) ^ (key->data[key_index] + (i % 2));
    }
}

void decrypt(struct Key* key, struct Data* data) {
    encrypt(key, data);
}

int main() {
    struct Key key;
    struct Data data;

    generate_key(&key);
    generate_data(&data);

    printf("Original data: %s\n", data.data);
    encrypt(&key, &data);
    printf("Encrypted data: %s\n", data.data);
    decrypt(&key, &data);
    printf("Decrypted data: %s\n", data.data);

    return 0;
}