//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        char c = rand() % 26 + 'a';
        key[i] = (rand() % 2 == 0)? c : c + ('A' - 'a');
    }
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    int j = 0;
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] = (block[k] + key[j % KEY_LENGTH]) % 26 + 'a';
            j++;
        }
        strcat(ciphertext, block);
    }
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    int j = 0;
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);
        for (int k = 0; k < BLOCK_SIZE; k++) {
            block[k] = (block[k] - key[j % KEY_LENGTH] + 26) % 26 + 'a';
            j++;
        }
        strcat(plaintext, block);
    }
}

int main() {
    srand(time(NULL));
    char key[KEY_LENGTH];
    generate_key(key);

    char plaintext[100] = "This is a secret message.";
    char ciphertext[200];
    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[200];
    decrypt(ciphertext, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}