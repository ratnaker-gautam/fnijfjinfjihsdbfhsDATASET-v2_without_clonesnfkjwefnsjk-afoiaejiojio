//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 64
#define PADDING_SIZE 64
#define BYTE_SIZE 8

void encrypt(char* input, char* output, char* key) {
    char block[BLOCK_SIZE];
    char keyBlock[KEY_SIZE];

    for (int i = 0; i < strlen(input); i += BLOCK_SIZE) {
        memcpy(block, input + i, BLOCK_SIZE);
        memcpy(keyBlock, key, KEY_SIZE);
        int keyIndex = i % KEY_SIZE;
        int blockIndex = (i - keyIndex) % BLOCK_SIZE;

        for (int j = 0; j < KEY_SIZE; j++) {
            keyBlock[j] ^= block[j + blockIndex];
        }

        memcpy(output + i, keyBlock, KEY_SIZE);
    }
}

void decrypt(char* input, char* output, char* key) {
    char block[BLOCK_SIZE];
    char keyBlock[KEY_SIZE];

    for (int i = 0; i < strlen(input); i += BLOCK_SIZE) {
        memcpy(block, input + i, BLOCK_SIZE);
        memcpy(keyBlock, key, KEY_SIZE);
        int keyIndex = i % KEY_SIZE;
        int blockIndex = (i - keyIndex) % BLOCK_SIZE;

        for (int j = 0; j < KEY_SIZE; j++) {
            keyBlock[j] ^= block[j + blockIndex];
        }

        memcpy(output + i, keyBlock, KEY_SIZE);
    }
}

int main() {
    char input[1000];
    char key[1000];
    char output[1000];

    printf("Enter plaintext: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = 0;

    encrypt(input, output, key);
    printf("Encrypted text: %s\n", output);

    decrypt(output, output, key);
    printf("Decrypted text: %s\n", output);

    return 0;
}