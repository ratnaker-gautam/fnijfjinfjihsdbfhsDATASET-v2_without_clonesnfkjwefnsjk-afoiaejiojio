//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 16

void encrypt(unsigned char* input, unsigned char* key, unsigned char* output, int length) {
    int i, j;
    for (i = 0; i < length; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            output[i + j] ^= input[i + j] ^ key[j];
        }
    }
}

void decrypt(unsigned char* input, unsigned char* key, unsigned char* output, int length) {
    int i, j;
    for (i = 0; i < length; i += BLOCK_SIZE) {
        for (j = 0; j < BLOCK_SIZE; j++) {
            output[i + j] ^= input[i + j] ^ key[j];
        }
    }
}

int main() {
    unsigned char input[] = "This is a secret message.";
    unsigned char key[KEY_SIZE];
    unsigned char output[strlen(input)];

    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }

    encrypt(input, key, output, strlen(input));
    printf("Encrypted: ");
    for (int i = 0; i < strlen(input); i++) {
        printf("%02X", output[i]);
    }
    printf("\n");

    decrypt(output, key, input, strlen(input));
    printf("Decrypted: ");
    for (int i = 0; i < strlen(input); i++) {
        printf("%02X", input[i]);
    }
    printf("\n");

    return 0;
}