//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    srand(time(NULL));
    for(int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH] = '\0';
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int plaintext_len = strlen(plaintext);
    int ciphertext_len = plaintext_len + 1;
    char* buffer = malloc(ciphertext_len * sizeof(char));
    memset(buffer, 0, ciphertext_len);

    int j = 0;
    for(int i = 0; i < plaintext_len; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';

        int k = 0;
        for(int l = 0; l < BLOCK_SIZE; l++) {
            char c = block[l];
            if(c >= 'a' && c <= 'z') {
                c = c - 'a' + key[k % KEY_LENGTH];
            } else if(c >= 'A' && c <= 'Z') {
                c = c - 'A' + key[k % KEY_LENGTH];
            } else {
                c = c;
            }
            buffer[j++] = c;
            k++;
        }
    }

    strcpy(ciphertext, buffer);
    free(buffer);
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int ciphertext_len = strlen(ciphertext);
    int plaintext_len = ciphertext_len - 1;
    char* buffer = malloc(plaintext_len * sizeof(char));
    memset(buffer, 0, plaintext_len);

    int j = 0;
    for(int i = 0; i < ciphertext_len; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        block[BLOCK_SIZE - 1] = '\0';

        int k = 0;
        for(int l = 0; l < BLOCK_SIZE; l++) {
            char c = block[l];
            if(c >= 'a' && c <= 'z') {
                c = c - key[k % KEY_LENGTH] + 'a';
            } else if(c >= 'A' && c <= 'Z') {
                c = c - key[k % KEY_LENGTH] + 'A';
            } else {
                c = c;
            }
            buffer[j++] = c;
            k++;
        }
    }

    strcpy(plaintext, buffer);
    free(buffer);
}

int main() {
    char plaintext[256];
    char ciphertext[256];
    char key[KEY_LENGTH + 1];

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    generate_key(key);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Plaintext: %s\n", plaintext);

    return 0;
}