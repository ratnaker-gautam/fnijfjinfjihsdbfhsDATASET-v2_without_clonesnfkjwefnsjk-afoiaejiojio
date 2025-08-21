//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16 // length of encryption key
#define BLOCK_SIZE 8 // size of each block of data

void generate_key(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncat(block, plaintext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = toupper(block[j]) ^ key[j % KEY_LENGTH];
        }

        strncat(ciphertext, block, BLOCK_SIZE);
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    for (int i = 0; i < strlen(ciphertext); i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncat(block, ciphertext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = toupper(block[j]) ^ key[j % KEY_LENGTH];
        }

        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    srand(time(NULL));
    char key[KEY_LENGTH + 1] = {0};
    generate_key(key);

    char plaintext[100] = "This is a secret message.";
    char ciphertext[100] = {0};

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[100] = {0};
    decrypt(ciphertext, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}