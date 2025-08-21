//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_PLAINTEXT_SIZE 1024
#define MAX_CIPHERTEXT_SIZE (MAX_PLAINTEXT_SIZE + 16) // 16 bytes for padding

void generate_key(char *key) {
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i = 0, j = 0;
    while (i < strlen(plaintext)) {
        if (isalpha(plaintext[i])) {
            ciphertext[j++] = (char) ((int) plaintext[i] + (int) key[i % MAX_KEY_SIZE]);
        }
        else {
            ciphertext[j++] = plaintext[i];
        }
        i++;
    }
    ciphertext[j] = '\0';
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i = 0, j = 0;
    while (i < strlen(ciphertext)) {
        if (isalpha(ciphertext[i])) {
            plaintext[j++] = (char) ((int) ciphertext[i] - (int) key[i % MAX_KEY_SIZE]);
        }
        else {
            plaintext[j++] = ciphertext[i];
        }
        i++;
    }
    plaintext[j] = '\0';
}

int main() {
    srand(time(NULL));
    char plaintext[MAX_PLAINTEXT_SIZE], key[MAX_KEY_SIZE], ciphertext[MAX_CIPHERTEXT_SIZE];
    printf("Enter plaintext to encrypt: ");
    fgets(plaintext, MAX_PLAINTEXT_SIZE, stdin);
    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Encrypted ciphertext: %s\n", ciphertext);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted plaintext: %s\n", plaintext);
    return 0;
}