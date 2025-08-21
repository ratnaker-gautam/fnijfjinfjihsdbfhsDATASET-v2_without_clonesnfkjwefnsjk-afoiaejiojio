//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 256
#define BUFFER_SIZE 1024

typedef struct {
    unsigned char key[KEY_SIZE];
    unsigned char iv[16];
} AES_KEY;

void generate_random_key(AES_KEY *key) {
    unsigned char rnd[KEY_SIZE];
    int i;

    for (i = 0; i < KEY_SIZE; i++) {
        rnd[i] = rand() & 0xff;
        key->key[i] = rnd[i];
    }
}

void print_key(AES_KEY *key) {
    int i;

    printf("Key: ");
    for (i = 0; i < KEY_SIZE; i++) {
        printf("%.2X ", key->key[i]);
    }
    printf("\n");
}

void aes_encrypt(unsigned char *plaintext, AES_KEY *key, unsigned char *ciphertext) {
    int len = strlen((char *)plaintext);
    unsigned char pt[BUFFER_SIZE];
    unsigned char ct[BUFFER_SIZE];

    memcpy(pt, plaintext, len);
    AES_cbc_encrypt((const unsigned char *)pt, (unsigned char *)ct, len, key, key->iv, 1);

    memcpy(ciphertext, ct, len);
}

int main() {
    srand(time(NULL));
    AES_KEY key;
    unsigned char plaintext[] = "Hello, World!";
    unsigned char ciphertext[sizeof(plaintext)];

    generate_random_key(&key);
    print_key(&key);

    aes_encrypt(plaintext, &key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: ");
    int i;
    for (i = 0; i < sizeof(ciphertext); i++) {
        printf("%.2X ", ciphertext[i]);
    }
    printf("\n");

    return 0;
}