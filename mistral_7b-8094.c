//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 256
#define BLOCK_SIZE 64
#define IV_SIZE 16

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
} keyIV;

void encryptBlock(unsigned char *plaintext, unsigned char *key, unsigned char *iv) {
    unsigned char ciphertext[BLOCK_SIZE];
    int i;

    for (i = 0; i < BLOCK_SIZE; i++) {
        unsigned char temp = plaintext[i] ^ key[i % KEY_SIZE] ^ iv[i % IV_SIZE];
        ciphertext[i] = temp;
    }

    memcpy(plaintext, ciphertext, BLOCK_SIZE);
}

void generateRandomKeyIV(keyIV *keyIV) {
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        keyIV->key[i] = (unsigned char) (rand() % 256);
    }

    for (i = 0; i < IV_SIZE; i++) {
        keyIV->iv[i] = (unsigned char) (rand() % 256);
    }
}

int main(int argc, char *argv[]) {
    keyIV keyIV;
    int i, len;
    unsigned char plaintext[1024];
    unsigned char ciphertext[1024];

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    fread(plaintext, 1, sizeof(plaintext), fp);
    fclose(fp);

    srand(time(NULL));
    generateRandomKeyIV(&keyIV);

    for (i = 0; i < sizeof(plaintext); i += BLOCK_SIZE) {
        len = (i + BLOCK_SIZE < sizeof(plaintext)) ? BLOCK_SIZE : (sizeof(plaintext) - i);
        encryptBlock(&plaintext[i], keyIV.key, keyIV.iv);
    }

    printf("Encrypted Key :\n");
    for (i = 0; i < KEY_SIZE; i++) {
        printf("%02x", keyIV.key[i]);
    }
    printf("\n");

    printf("Encrypted IV :\n");
    for (i = 0; i < IV_SIZE; i++) {
        printf("%02x", keyIV.iv[i]);
    }
    printf("\n");

    printf("Encrypted Data :\n");
    for (i = 0; i < sizeof(plaintext); i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    return 0;
}