//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16

unsigned char key[KEY_SIZE];
unsigned char iv[BLOCK_SIZE];

void generate_key(void)
{
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(void)
{
    int i;

    for (i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char *plaintext, unsigned char *ciphertext)
{
    int i;

    for (i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i];
    }
}

void decrypt_block(unsigned char *ciphertext, unsigned char *plaintext)
{
    int i;

    for (i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i];
    }
}

void encrypt_cfb(unsigned char *plaintext, unsigned char *ciphertext, int length)
{
    int i;
    unsigned char feedback[BLOCK_SIZE];

    memcpy(feedback, iv, BLOCK_SIZE);

    for (i = 0; i < length; i++) {
        encrypt_block(feedback, feedback);
        ciphertext[i] = plaintext[i] ^ feedback[0];
    }
}

void decrypt_cfb(unsigned char *ciphertext, unsigned char *plaintext, int length)
{
    int i;
    unsigned char feedback[BLOCK_SIZE];

    memcpy(feedback, iv, BLOCK_SIZE);

    for (i = 0; i < length; i++) {
        encrypt_block(feedback, feedback);
        plaintext[i] = ciphertext[i] ^ feedback[0];
    }
}

int main(void)
{
    unsigned char plaintext[] = "This is a secret message.";
    unsigned char ciphertext[sizeof(plaintext)];
    int length = strlen(plaintext);

    generate_key();
    generate_iv();

    encrypt_cfb(plaintext, ciphertext, length);
    decrypt_cfb(ciphertext, plaintext, length);

    printf("%s\n", plaintext);

    return 0;
}