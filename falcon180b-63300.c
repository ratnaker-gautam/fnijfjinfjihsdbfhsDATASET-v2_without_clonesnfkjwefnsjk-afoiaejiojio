//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 64

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char *key, char *plaintext, char *ciphertext) {
    int i, j, k;
    char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        strncpy(temp, plaintext + i, BLOCK_SIZE);
        temp[BLOCK_SIZE] = '\0';

        for (j = 0; j < strlen(temp); j++) {
            if (isalpha(temp[j])) {
                temp[j] = temp[j] + key[j % KEY_LENGTH];
            }
        }

        strcat(ciphertext, temp);
    }
}

void decrypt(char *key, char *ciphertext, char *plaintext) {
    int i, j, k;
    char temp[BLOCK_SIZE];

    for (i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        strncpy(temp, ciphertext + i, BLOCK_SIZE);
        temp[BLOCK_SIZE] = '\0';

        for (j = 0; j < strlen(temp); j++) {
            if (isalpha(temp[j])) {
                temp[j] = temp[j] - key[j % KEY_LENGTH];
            }
        }

        strcat(plaintext, temp);
    }
}

int main() {
    char key[KEY_LENGTH + 1];
    char plaintext[1000];
    char ciphertext[1000];

    generate_key(key);

    printf("Enter plaintext: ");
    fgets(plaintext, 1000, stdin);

    encrypt(key, plaintext, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(key, ciphertext, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}