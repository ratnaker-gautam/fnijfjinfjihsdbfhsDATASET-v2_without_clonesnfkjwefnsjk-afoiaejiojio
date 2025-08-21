//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 64
#define MAX_MSG_LEN 1024
#define MAX_CIPHER_LEN (MAX_MSG_LEN + 1)

typedef struct {
    int n;
    int e;
} RSAKey;

void generate_keys(RSAKey *key) {
    int i;
    for (i = 0; i < 2; i++) {
        key->n = 0;
        do {
            key->n = rand() % 1024;
        } while (key->n == 0);
        key->e = 65537;
    }
}

void encrypt(char *message, int message_len, RSAKey *key, char *cipher) {
    int i, j;
    char *p, *q;
    int n = key->n;
    int e = key->e;

    for (i = 0, p = message, q = cipher; i < message_len; i++, p++, q++) {
        if (isalpha(*p)) {
            *q = (*p + e) % 26;
        } else {
            *q = *p;
        }
    }
}

void decrypt(char *cipher, int cipher_len, RSAKey *key, char *message) {
    int i, j;
    char *p, *q;
    int n = key->n;
    int e = key->e;

    for (i = 0, p = cipher, q = message; i < cipher_len; i++, p++, q++) {
        if (isalpha(*p)) {
            *q = (*p - e + 26) % 26;
        } else {
            *q = *p;
        }
    }
}

int main() {
    RSAKey key;
    char message[MAX_MSG_LEN];
    char cipher[MAX_CIPHER_LEN];

    printf("Enter a message: ");
    fgets(message, MAX_MSG_LEN, stdin);

    generate_keys(&key);

    encrypt(message, strlen(message), &key, cipher);

    printf("Encrypted message: %s\n", cipher);

    decrypt(cipher, strlen(cipher), &key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}