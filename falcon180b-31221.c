//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 16
#define MAX_DATA_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
    char encrypted_data[MAX_DATA_LENGTH];
} EncryptionData;

void generate_key(EncryptionData *data) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        data->key[i] = rand() % 26 + 'A';
    }
    data->key[MAX_KEY_LENGTH - 1] = '\0';
}

void encrypt(EncryptionData *data) {
    for (int i = 0; i < strlen(data->data); i++) {
        if (isalpha(data->data[i])) {
            data->encrypted_data[i] = data->key[(int)data->data[i] - 65] + 65;
        } else {
            data->encrypted_data[i] = data->data[i];
        }
    }
    data->encrypted_data[strlen(data->data)] = '\0';
}

void decrypt(EncryptionData *data) {
    for (int i = 0; i < strlen(data->encrypted_data); i++) {
        if (isalpha(data->encrypted_data[i])) {
            data->data[i] = data->encrypted_data[i] - 65;
        } else {
            data->data[i] = data->encrypted_data[i];
        }
    }
    data->data[strlen(data->encrypted_data)] = '\0';
}

int main() {
    EncryptionData data;

    srand(time(NULL));
    generate_key(&data);

    printf("Key: %s\n", data.key);

    printf("Enter data to encrypt: ");
    scanf("%s", data.data);

    encrypt(&data);

    printf("Encrypted data: %s\n", data.encrypted_data);

    printf("Enter encrypted data to decrypt: ");
    scanf("%s", data.encrypted_data);

    decrypt(&data);

    printf("Decrypted data: %s\n", data.data);

    return 0;
}