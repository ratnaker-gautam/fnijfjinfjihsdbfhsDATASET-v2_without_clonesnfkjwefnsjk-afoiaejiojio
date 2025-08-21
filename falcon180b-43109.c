//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_STRING_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char plaintext[MAX_STRING_LENGTH];
    char ciphertext[MAX_STRING_LENGTH];
} crypt_t;

void generate_key(crypt_t *crypt) {
    char key[MAX_KEY_LENGTH];
    int key_length = 0;
    while (key_length < MAX_KEY_LENGTH) {
        char c = rand() % 26 + 'a';
        if (isalpha(c)) {
            key[key_length] = c;
            key_length++;
        }
    }
    strncpy(crypt->key, key, MAX_KEY_LENGTH);
    crypt->key_length = key_length;
}

void encrypt(crypt_t *crypt) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(crypt->plaintext); i++) {
        char c = crypt->plaintext[i];
        if (isalpha(c)) {
            j = (j + (c - 'a' + 1)) % 26;
            c = 'a' + j;
        }
        crypt->ciphertext[i] = c;
    }
}

void decrypt(crypt_t *crypt) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(crypt->ciphertext); i++) {
        char c = crypt->ciphertext[i];
        if (isalpha(c)) {
            j = (j - (c - 'a' + 1) + 26) % 26;
            c = 'a' + j;
        }
        crypt->plaintext[i] = c;
    }
}

int main() {
    crypt_t crypt;
    generate_key(&crypt);
    printf("Key: %s\n", crypt.key);
    printf("Plaintext: ");
    fgets(crypt.plaintext, MAX_STRING_LENGTH, stdin);
    encrypt(&crypt);
    printf("Ciphertext: %s\n", crypt.ciphertext);
    decrypt(&crypt);
    printf("Decrypted plaintext: %s\n", crypt.plaintext);
    return 0;
}