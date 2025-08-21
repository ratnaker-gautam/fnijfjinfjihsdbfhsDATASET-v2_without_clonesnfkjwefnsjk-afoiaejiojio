//Falcon-180B DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *key, char *input, char *output) {
    int i, j, k;
    char buffer[BLOCK_SIZE];

    for (i = 0, j = 0; i < strlen(input); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(buffer, input + i, BLOCK_SIZE);
        for (k = 0; k < BLOCK_SIZE; k++) {
            buffer[k] ^= key[j % KEY_SIZE];
        }
        strncat(output, buffer, BLOCK_SIZE);
    }
}

void decrypt(char *key, char *input, char *output) {
    int i, j, k;
    char buffer[BLOCK_SIZE];

    for (i = 0, j = 0; i < strlen(input); i += BLOCK_SIZE, j += BLOCK_SIZE) {
        strncpy(buffer, input + i, BLOCK_SIZE);
        for (k = 0; k < BLOCK_SIZE; k++) {
            buffer[k] ^= key[j % KEY_SIZE];
        }
        strncat(output, buffer, BLOCK_SIZE);
    }
}

int main() {
    char key[KEY_SIZE];
    char input[1000];
    char output[1000];

    printf("Enter the plaintext message: ");
    fgets(input, sizeof(input), stdin);

    generate_key(key);

    encrypt(key, input, output);

    printf("Encrypted message: %s\n", output);

    decrypt(key, output, input);

    printf("Decrypted message: %s\n", input);

    return 0;
}