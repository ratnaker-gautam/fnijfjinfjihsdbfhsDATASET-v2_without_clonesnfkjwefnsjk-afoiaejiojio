//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16

void generate_key(char* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int i, j;
    srand(time(NULL));

    for (i = 0; i < KEY_LENGTH; i++) {
        j = rand() % strlen(charset);
        key[i] = charset[j];
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(plaintext); i++, j++) {
        if (j == KEY_LENGTH) {
            j = 0;
        }
        ciphertext[i] = plaintext[i] ^ key[j];
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int i, j;
    for (i = 0, j = 0; i < strlen(ciphertext); i++, j++) {
        if (j == KEY_LENGTH) {
            j = 0;
        }
        plaintext[i] = ciphertext[i] ^ key[j];
    }
}

int main() {
    char plaintext[100] = "Hello, world!";
    char key[KEY_LENGTH];
    char ciphertext[100];

    generate_key(key);
    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Key: %s\n", key);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}