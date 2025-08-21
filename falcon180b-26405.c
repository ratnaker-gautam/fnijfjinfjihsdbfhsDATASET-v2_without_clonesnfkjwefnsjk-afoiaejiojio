//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_DATA_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char data[MAX_DATA_SIZE];
    int data_size;
} Cryptography;

void generate_key(Cryptography *cryptography) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        cryptography->key[i] = rand() % 26 + 'a';
    }
    cryptography->key_size = MAX_KEY_SIZE;
}

void generate_data(Cryptography *cryptography) {
    int i;
    for (i = 0; i < MAX_DATA_SIZE; i++) {
        cryptography->data[i] = rand() % 26 + 'a';
    }
    cryptography->data_size = MAX_DATA_SIZE;
}

void encrypt(Cryptography *cryptography) {
    int i, j;
    for (i = 0, j = 0; i < cryptography->data_size; i++) {
        cryptography->data[i] = cryptography->data[i] + cryptography->key[j];
        if (cryptography->data[i] > 'z') {
            cryptography->data[i] = cryptography->data[i] - 26;
        }
        j++;
        if (j == cryptography->key_size) {
            j = 0;
        }
    }
}

void decrypt(Cryptography *cryptography) {
    int i, j;
    for (i = 0, j = 0; i < cryptography->data_size; i++) {
        cryptography->data[i] = cryptography->data[i] - cryptography->key[j];
        if (cryptography->data[i] < 'a') {
            cryptography->data[i] = cryptography->data[i] + 26;
        }
        j++;
        if (j == cryptography->key_size) {
            j = 0;
        }
    }
}

int main() {
    Cryptography cryptography;
    generate_key(&cryptography);
    generate_data(&cryptography);

    printf("Original data: %s\n", cryptography.data);
    encrypt(&cryptography);
    printf("Encrypted data: %s\n", cryptography.data);
    decrypt(&cryptography);
    printf("Decrypted data: %s\n", cryptography.data);

    return 0;
}