//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define KEY_LEN 32

char key[KEY_LEN] = "mysecretkey123";

void encrypt(char *plaintext, char *ciphertext) {
    int i, j, n = strlen(plaintext);
    char temp[MAX_LEN];

    for (i = 0, j = 0; i < n; ++i) {
        if (isalpha(plaintext[i])) {
            temp[j++] = plaintext[i] ^ key[i % KEY_LEN];
        } else {
            temp[j++] = plaintext[i];
        }
    }

    strcpy(ciphertext, temp);
}

void decrypt(char *ciphertext, char *plaintext) {
    int i, j, n = strlen(ciphertext);
    char temp[MAX_LEN];

    for (i = 0, j = 0; i < n; ++i) {
        if (isalpha(ciphertext[i])) {
            temp[j++] = ciphertext[i] ^ key[i % KEY_LEN];
        } else {
            temp[j++] = ciphertext[i];
        }
    }

    strcpy(plaintext, temp);
}

int main() {
    char plaintext[MAX_LEN] = "Hello, World!";
    char ciphertext[MAX_LEN];

    encrypt(plaintext, ciphertext);

    printf("Encrypted text: %s\n", ciphertext);

    char decrypted_text[MAX_LEN];

    decrypt(ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}