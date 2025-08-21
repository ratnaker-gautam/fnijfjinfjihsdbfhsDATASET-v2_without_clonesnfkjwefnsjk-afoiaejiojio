//Code Llama-13B DATASET v1.0 Category: File Encyptor ; Style: surprised
/*
 * File Encryptor
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024
#define KEY_SIZE 32

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j, k;
    for (i = 0, j = 0, k = 0; i < strlen(plaintext); i++) {
        ciphertext[i] = plaintext[i] ^ key[k];
        k++;
        if (k >= KEY_SIZE) {
            k = 0;
        }
    }
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j, k;
    for (i = 0, j = 0, k = 0; i < strlen(ciphertext); i++) {
        plaintext[i] = ciphertext[i] ^ key[k];
        k++;
        if (k >= KEY_SIZE) {
            k = 0;
        }
    }
}

int main() {
    char plaintext[BUFSIZE];
    char key[KEY_SIZE];
    char ciphertext[BUFSIZE];

    printf("Enter the plaintext: ");
    fgets(plaintext, BUFSIZE, stdin);
    printf("Enter the key: ");
    fgets(key, KEY_SIZE, stdin);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Plaintext: %s\n", plaintext);

    return 0;
}