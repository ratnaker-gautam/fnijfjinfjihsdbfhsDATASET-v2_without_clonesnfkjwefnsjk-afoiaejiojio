//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 256
#define MAX_PLAIN_TEXT_LEN 1024
#define MAX_CIPHER_TEXT_LEN (MAX_PLAIN_TEXT_LEN + 1)

typedef struct {
    char *key;
    int key_len;
} Key;

void generate_key(Key *key, int key_len) {
    char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+={}[]|\\:;\"'<>,.?/";
    int i;

    for (i = 0; i < key_len; i++) {
        key->key[i] = chars[rand() % strlen(chars)];
    }

    key->key[key_len] = '\0';
}

void encrypt(char *plain_text, Key *key, char *cipher_text) {
    int i, j;

    for (i = 0, j = 0; i < strlen(plain_text); i++) {
        if (isalpha(plain_text[i])) {
            cipher_text[j++] = plain_text[i] + key->key[i % key->key_len];
        } else {
            cipher_text[j++] = plain_text[i];
        }
    }

    cipher_text[j] = '\0';
}

void decrypt(char *cipher_text, Key *key, char *plain_text) {
    int i, j;

    for (i = 0, j = 0; i < strlen(cipher_text); i++) {
        if (isalpha(cipher_text[i])) {
            plain_text[j++] = cipher_text[i] - key->key[i % key->key_len];
        } else {
            plain_text[j++] = cipher_text[i];
        }
    }

    plain_text[j] = '\0';
}

int main() {
    Key key;
    char plain_text[MAX_PLAIN_TEXT_LEN];
    char cipher_text[MAX_CIPHER_TEXT_LEN];

    printf("Enter plain text (max %d characters): ", MAX_PLAIN_TEXT_LEN - 1);
    fgets(plain_text, MAX_PLAIN_TEXT_LEN, stdin);

    generate_key(&key, rand() % MAX_KEY_LEN + 1);

    encrypt(plain_text, &key, cipher_text);

    printf("Cipher text: %s\n", cipher_text);

    decrypt(cipher_text, &key, plain_text);

    printf("Plain text: %s\n", plain_text);

    return 0;
}