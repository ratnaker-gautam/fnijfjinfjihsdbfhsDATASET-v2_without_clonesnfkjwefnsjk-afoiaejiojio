//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_PLAINTEXT_LENGTH 1024

typedef struct {
    unsigned char key[MAX_KEY_LENGTH];
    int keylen;
} Key;

void generate_random_key(Key* key) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key->key[i] = rand() % 256;
    }
    key->keylen = rand() % MAX_KEY_LENGTH + 1;
}

void encrypt(Key* key, unsigned char* plaintext, int plaintext_len, unsigned char* ciphertext) {
    for (int i = 0; i < plaintext_len; i++) {
        ciphertext[i] = plaintext[i] ^ key->key[i % key->keylen];
    }
}

void decrypt(Key* key, unsigned char* ciphertext, int ciphertext_len, unsigned char* plaintext) {
    for (int i = 0; i < ciphertext_len; i++) {
        plaintext[i] = ciphertext[i] ^ key->key[i % key->keylen];
    }
}

int main() {
    Key key;
    generate_random_key(&key);

    unsigned char plaintext[MAX_PLAINTEXT_LENGTH];
    printf("Enter plaintext (up to %d bytes):\n", MAX_PLAINTEXT_LENGTH);
    fgets(plaintext, MAX_PLAINTEXT_LENGTH, stdin);
    int plaintext_len = strlen(plaintext);

    unsigned char ciphertext[MAX_PLAINTEXT_LENGTH];
    encrypt(&key, plaintext, plaintext_len, ciphertext);

    printf("Ciphertext:\n");
    for (int i = 0; i < plaintext_len; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    unsigned char decrypted_plaintext[MAX_PLAINTEXT_LENGTH];
    decrypt(&key, ciphertext, plaintext_len, decrypted_plaintext);

    printf("Decrypted plaintext:\n");
    for (int i = 0; i < plaintext_len; i++) {
        printf("%c", decrypted_plaintext[i]);
    }
    printf("\n");

    return 0;
}