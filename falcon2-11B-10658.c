//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: Cryptic
#include <stdio.h>
#include <string.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16

void encrypt(unsigned char *plain, unsigned char *key, unsigned char *cipher) {
    int i;
    unsigned char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(plain); i += BLOCK_SIZE) {
        memcpy(temp, plain + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            temp[j] ^= key[j % KEY_SIZE];
        }
        memcpy(cipher + i, temp, BLOCK_SIZE);
    }
}

void decrypt(unsigned char *cipher, unsigned char *key, unsigned char *plain) {
    int i;
    unsigned char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(cipher); i += BLOCK_SIZE) {
        memcpy(temp, cipher + i, BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            temp[j] ^= key[j % KEY_SIZE];
        }
        memcpy(plain + i, temp, BLOCK_SIZE);
    }
}

int main() {
    unsigned char plain[100];
    unsigned char key[KEY_SIZE];
    unsigned char cipher[100];

    printf("Enter plaintext: ");
    fgets(plain, sizeof(plain), stdin);

    printf("Enter key: ");
    fgets(key, sizeof(key), stdin);

    printf("Encrypted text: ");
    encrypt(plain, key, cipher);

    printf("Decrypted text: ");
    decrypt(cipher, key, plain);

    printf("%s\n", plain);

    return 0;
}