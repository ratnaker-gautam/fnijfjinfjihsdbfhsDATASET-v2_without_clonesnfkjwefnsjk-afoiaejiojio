//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 25
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_SIZE];
    int pos;
} Key;

void generateKey(Key *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key->key[i] = rand() % 26 + 'A';
    }
    key->pos = 0;
}

int encryptByte(char plaintext, Key *key) {
    char temp = plaintext;
    int encrypted = 0;

    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (key->pos >= KEY_SIZE) key->pos = 0;
        encrypted ^= plaintext ^ key->key[key->pos];
        plaintext = temp;
        key->pos++;
    }

    return encrypted;
}

void printEncryptedBytes(int *buffer, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d ", buffer[i]);
    }
    printf("\n");
}

int main() {
    int bufferSize = 10;
    int *buffer = malloc(bufferSize * sizeof(int));
    Key key;

    srand(time(NULL));
    generateKey(&key);

    printf("Enter plaintext: ");
    char plaintext[KEY_SIZE];
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    int plaintextLength = strlen(plaintext);

    for (int i = 0; i < plaintextLength; i += BLOCK_SIZE) {
        int blockSize = (i + BLOCK_SIZE > plaintextLength) ? (plaintextLength - i) : BLOCK_SIZE;
        for (int j = 0; j < blockSize; j++) {
            buffer[i + j] = encryptByte(plaintext[i + j], &key);
        }
    }

    printEncryptedBytes(buffer, bufferSize);

    free(buffer);

    return 0;
}