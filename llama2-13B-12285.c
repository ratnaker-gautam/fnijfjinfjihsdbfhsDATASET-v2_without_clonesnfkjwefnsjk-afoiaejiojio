//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 10

void encryption(char *plaintext, char *ciphertext);
void decryption(char *ciphertext, char *plaintext);

int main() {
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];

    printf("Enter plaintext: ");
    fgets(plaintext, BLOCK_SIZE, stdin);

    encryption(plaintext, ciphertext);

    printf("Encrypted text: %s\n", ciphertext);

    decryption(ciphertext, plaintext);

    printf("Decrypted text: %s\n", plaintext);

    return 0;
}

void encryption(char *plaintext, char *ciphertext) {
    int i, j, k;
    char key[KEY_SIZE];
    char temp[BLOCK_SIZE];

    // Generate a random key
    srand(time(NULL));
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = 'a' + (rand() % 26);
    }

    // Encrypt the plaintext
    for (i = 0; i < BLOCK_SIZE; i++) {
        temp[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }

    // XOR the temp array with the ciphertext
    for (j = 0; j < BLOCK_SIZE; j++) {
        ciphertext[j] = temp[j] ^ ciphertext[j];
    }
}

void decryption(char *ciphertext, char *plaintext) {
    int i, j, k;
    char key[KEY_SIZE];
    char temp[BLOCK_SIZE];

    // Generate a random key
    srand(time(NULL));
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = 'a' + (rand() % 26);
    }

    // Decrypt the ciphertext
    for (i = 0; i < BLOCK_SIZE; i++) {
        temp[i] = ciphertext[i] ^ key[i % KEY_SIZE];
    }

    // XOR the temp array with the plaintext
    for (j = 0; j < BLOCK_SIZE; j++) {
        plaintext[j] = temp[j] ^ plaintext[j];
    }
}