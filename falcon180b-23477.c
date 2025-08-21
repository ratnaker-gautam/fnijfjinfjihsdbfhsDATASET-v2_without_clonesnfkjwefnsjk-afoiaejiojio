//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char *key)
{
    time_t now;
    time(&now);
    srand(now);
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext)
{
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i++, j++) {
        if (j == KEY_SIZE) {
            j = 0;
        }
        ciphertext[i] = plaintext[i] ^ key[j];
    }
}

void decrypt(unsigned char *ciphertext, unsigned char *key, unsigned char *plaintext)
{
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++, j++) {
        if (j == KEY_SIZE) {
            j = 0;
        }
        plaintext[i] = ciphertext[i] ^ key[j];
    }
}

int main()
{
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[100] = "This is a secret message.";
    unsigned char ciphertext[100];

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    for (int i = 0; i < strlen(ciphertext); i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted message: %s\n", plaintext);

    return 0;
}