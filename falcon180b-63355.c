//Falcon-180B DATASET v1.0 Category: Encryption ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 256
#define MAX_PLAINTEXT_SIZE 1024

void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void xor_encrypt(char *plaintext, char *key, int key_size, char *ciphertext) {
    int plaintext_size = strlen(plaintext);
    int key_index = 0;

    for (int i = 0; i < plaintext_size; i++) {
        ciphertext[i] = plaintext[i] ^ key[key_index];
        key_index = (key_index + 1) % key_size;
    }

    ciphertext[plaintext_size] = '\0';
}

void xor_decrypt(char *ciphertext, char *key, int key_size, char *plaintext) {
    int ciphertext_size = strlen(ciphertext);
    int key_index = 0;

    for (int i = 0; i < ciphertext_size; i++) {
        plaintext[i] = ciphertext[i] ^ key[key_index];
        key_index = (key_index + 1) % key_size;
    }

    plaintext[ciphertext_size] = '\0';
}

int main() {
    char plaintext[MAX_PLAINTEXT_SIZE];
    char key[MAX_KEY_SIZE];
    char ciphertext[MAX_PLAINTEXT_SIZE];

    printf("Enter plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_SIZE, stdin);

    generate_key(key, MAX_KEY_SIZE);

    xor_encrypt(plaintext, key, MAX_KEY_SIZE, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    xor_decrypt(ciphertext, key, MAX_KEY_SIZE, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}