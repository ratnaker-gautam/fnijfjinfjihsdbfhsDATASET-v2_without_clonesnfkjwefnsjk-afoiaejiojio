//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 25
#define BLOCK_SIZE 10
#define CHAR_SIZE 256

typedef struct {
    char key[KEY_LENGTH];
    char iv[BLOCK_SIZE];
} encryption_key;

void randomize(char *buf, int len) {
    for (int i = 0; i < len; i++) {
        buf[i] = rand() % CHAR_SIZE;
    }
}

void print_key(encryption_key *key) {
    printf("Key : ");
    for (int i = 0; i < KEY_LENGTH; i++) {
        printf("%c", key->key[i]);
    }
    printf("\n");
}

void print_iv(encryption_key *key) {
    printf("IV  : ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", key->iv[i]);
    }
    printf("\n");
}

void xor_bytes(char *dst, char *src, int len) {
    for (int i = 0; i < len; i++) {
        dst[i] ^= src[i];
    }
}

void encrypt_block(char *plaintext, encryption_key *key) {
    char ciphertext[BLOCK_SIZE];
    randomize(key->iv, BLOCK_SIZE);

    xor_bytes(ciphertext, key->iv, BLOCK_SIZE);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        char byte = plaintext[i * BLOCK_SIZE];
        for (int j = 0; j < KEY_LENGTH; j++) {
            byte ^= key->key[j % KEY_LENGTH];
        }
        ciphertext[i] = byte;
    }

    xor_bytes(ciphertext, key->iv, BLOCK_SIZE);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i * BLOCK_SIZE] = ciphertext[i];
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    encryption_key key;
    char plaintext[BLOCK_SIZE * 5];

    printf("Enter your encryption key : ");
    fgets(key.key, KEY_LENGTH, stdin);

    print_key(&key);

    randomize(key.iv, BLOCK_SIZE);
    print_iv(&key);

    printf("Enter plaintext : ");
    fgets(plaintext, sizeof(plaintext), stdin);

    int plaintext_len = strlen(plaintext);

    for (int i = 0; i < plaintext_len / BLOCK_SIZE; i++) {
        encrypt_block(plaintext + i * BLOCK_SIZE, &key);
    }

    printf("Encrypted plaintext : %s\n", plaintext);

    return 0;
}