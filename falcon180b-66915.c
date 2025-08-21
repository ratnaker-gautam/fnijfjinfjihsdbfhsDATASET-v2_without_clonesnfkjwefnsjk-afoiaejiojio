//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define KEY_SIZE 16
#define BLOCK_SIZE 16
#define NUM_ROUNDS 4

typedef struct {
    char key[KEY_SIZE];
    int rounds;
} CaesarCipher;

void generate_key(CaesarCipher *cipher, int key_size) {
    int i;
    for (i = 0; i < key_size; i++) {
        cipher->key[i] = rand() % ALPHABET_SIZE + 'A';
    }
}

int main() {
    CaesarCipher cipher;
    generate_key(&cipher, KEY_SIZE);
    printf("Key: %s\n", cipher.key);

    char plaintext[] = "The quick brown fox jumps over the lazy dog.";
    int plaintext_len = strlen(plaintext);
    char ciphertext[plaintext_len + 1];
    int ciphertext_len = 0;

    int i;
    for (i = 0; i < plaintext_len; i++) {
        char c = tolower(plaintext[i]);
        if (isalpha(c)) {
            int j;
            for (j = 0; j < cipher.rounds; j++) {
                c = (c + cipher.key[j % KEY_SIZE] - 'A' + 'Z') % ALPHABET_SIZE + 'A';
            }
            ciphertext[ciphertext_len++] = c;
        } else {
            ciphertext[ciphertext_len++] = c;
        }
    }
    ciphertext[ciphertext_len] = '\0';

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    return 0;
}