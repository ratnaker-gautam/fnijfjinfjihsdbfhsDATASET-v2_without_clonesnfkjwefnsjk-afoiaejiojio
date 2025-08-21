//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            plaintext[i] = toupper(plaintext[i]);
        }
        if (j == KEY_SIZE) {
            j = 0;
        }
        ciphertext[i] = plaintext[i] ^ key[j];
        j++;
    }
    ciphertext[i] = '\0';
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            ciphertext[i] = toupper(ciphertext[i]);
        }
        plaintext[i] = ciphertext[i] ^ key[j];
        j++;
        if (j == KEY_SIZE) {
            j = 0;
        }
    }
    plaintext[i] = '\0';
}

int main() {
    char plaintext[1000], key[KEY_SIZE + 1], ciphertext[1000];
    generate_key(key);
    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted text: %s\n", plaintext);
    return 0;
}