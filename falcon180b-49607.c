//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_PLAIN_TEXT_SIZE 1000
#define MAX_CIPHER_TEXT_SIZE (MAX_PLAIN_TEXT_SIZE * 2)

typedef struct {
    char key[MAX_KEY_SIZE];
    char plain_text[MAX_PLAIN_TEXT_SIZE];
    char cipher_text[MAX_CIPHER_TEXT_SIZE];
} encryption_data;

void generate_key(encryption_data *encryption_data) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        encryption_data->key[i] = rand() % 26 + 'a';
    }
    encryption_data->key[MAX_KEY_SIZE - 1] = '\0';
}

void encrypt(encryption_data *encryption_data) {
    int i, j;
    for (i = 0, j = 0; i < strlen(encryption_data->plain_text); i++) {
        if (isalpha(encryption_data->plain_text[i])) {
            encryption_data->cipher_text[j++] = encryption_data->key[(int)encryption_data->plain_text[i] - 97];
        } else {
            encryption_data->cipher_text[j++] = encryption_data->plain_text[i];
        }
    }
    encryption_data->cipher_text[j] = '\0';
}

void decrypt(encryption_data *encryption_data) {
    int i, j;
    for (i = 0, j = 0; i < strlen(encryption_data->cipher_text); i++) {
        if (isalpha(encryption_data->cipher_text[i])) {
            encryption_data->plain_text[j++] = encryption_data->key[(int)encryption_data->cipher_text[i] - 97];
        } else {
            encryption_data->plain_text[j++] = encryption_data->cipher_text[i];
        }
    }
    encryption_data->plain_text[j] = '\0';
}

int main() {
    encryption_data encryption_data;
    generate_key(&encryption_data);
    printf("Enter plain text: ");
    scanf("%s", encryption_data.plain_text);
    encrypt(&encryption_data);
    printf("Encrypted text: %s\n", encryption_data.cipher_text);
    decrypt(&encryption_data);
    printf("Decrypted text: %s\n", encryption_data.plain_text);
    return 0;
}