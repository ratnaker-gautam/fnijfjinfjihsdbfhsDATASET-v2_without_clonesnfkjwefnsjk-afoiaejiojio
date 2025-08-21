//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_TEXT_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char text[MAX_TEXT_SIZE];
} cipher_t;

void generate_key(char* key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

void generate_text(char* text) {
    int i;
    for (i = 0; i < MAX_TEXT_SIZE; i++) {
        text[i] = rand() % 26 + 'A';
    }
    text[MAX_TEXT_SIZE - 1] = '\0';
}

void encrypt(cipher_t* cipher) {
    int i;
    for (i = 0; i < strlen(cipher->text); i++) {
        cipher->text[i] = cipher->text[i] + cipher->key[i % strlen(cipher->key)];
        if (cipher->text[i] > 'Z') {
            cipher->text[i] = cipher->text[i] - 26;
        }
    }
}

void decrypt(cipher_t* cipher) {
    int i;
    for (i = 0; i < strlen(cipher->text); i++) {
        cipher->text[i] = cipher->text[i] - cipher->key[i % strlen(cipher->key)];
        if (cipher->text[i] < 'A') {
            cipher->text[i] = cipher->text[i] + 26;
        }
    }
}

int main() {
    cipher_t cipher;
    srand(time(NULL));
    generate_key(cipher.key);
    generate_text(cipher.text);

    printf("Original Text: %s\n", cipher.text);
    encrypt(&cipher);
    printf("Encrypted Text: %s\n", cipher.text);
    decrypt(&cipher);
    printf("Decrypted Text: %s\n", cipher.text);

    return 0;
}