//Falcon-180B DATASET v1.0 Category: Encryption ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 64
#define MAX_DATA_LENGTH 1024

void generate_key(char *key, int length) {
    int i;
    for (i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(char *data, char *key, char *encrypted_data) {
    int i, j;
    for (i = 0, j = 0; i < strlen(data); i++) {
        if (isalpha(data[i])) {
            encrypted_data[j] = ((data[i] - 'a' + 13) % 26) + 'a';
            j++;
        } else {
            encrypted_data[j] = data[i];
            j++;
        }
    }
    encrypted_data[j] = '\0';
}

void decrypt(char *encrypted_data, char *key, char *data) {
    int i, j;
    for (i = 0, j = 0; i < strlen(encrypted_data); i++) {
        if (isalpha(encrypted_data[i])) {
            data[j] = ((encrypted_data[i] - 'a' - 13 + 26) % 26) + 'a';
            j++;
        } else {
            data[j] = encrypted_data[i];
            j++;
        }
    }
    data[j] = '\0';
}

int main() {
    char data[MAX_DATA_LENGTH];
    char key[MAX_KEY_LENGTH];
    char encrypted_data[MAX_DATA_LENGTH];
    char decrypted_data[MAX_DATA_LENGTH];

    printf("Enter data to encrypt: ");
    fgets(data, MAX_DATA_LENGTH, stdin);

    generate_key(key, rand() % MAX_KEY_LENGTH + 1);

    encrypt(data, key, encrypted_data);

    printf("Encrypted data: %s\n", encrypted_data);

    decrypt(encrypted_data, key, decrypted_data);

    printf("Decrypted data: %s\n", decrypted_data);

    return 0;
}