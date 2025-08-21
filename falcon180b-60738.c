//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BLOCK_SIZE 64
#define KEY_LENGTH 32

void encrypt(char *input, char *key, char *output) {
    int i, j, n;
    char buffer[BLOCK_SIZE];
    char *p;
    unsigned char key_byte;

    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            key_byte = key[i % KEY_LENGTH];
            input[i] = input[i] ^ key_byte;
        }
    }

    n = strlen(input);
    p = input;
    while (n % BLOCK_SIZE!= 0) {
        strcat(p, " ");
        n++;
    }

    for (i = 0; i < n / BLOCK_SIZE; i++) {
        strncpy(buffer, p + i * BLOCK_SIZE, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            key_byte = key[i * BLOCK_SIZE + j];
            buffer[j] = buffer[j] ^ key_byte;
        }
        strcat(output, buffer);
    }
}

int main() {
    char input[1000], key[KEY_LENGTH], output[1000];

    printf("Enter the text to encrypt: ");
    fgets(input, 1000, stdin);

    printf("Enter the encryption key: ");
    fgets(key, KEY_LENGTH, stdin);

    encrypt(input, key, output);

    printf("Encrypted text: %s\n", output);

    return 0;
}