//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16 // length of encryption key
#define BLOCK_SIZE 8 // size of each block of data to be encrypted/decrypted

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A'; // generate a random uppercase letter
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int plaintext_length = strlen(plaintext);
    int ciphertext_length = plaintext_length + 1; // add 1 for null terminator
    ciphertext[ciphertext_length - 1] = '\0';

    for (int i = 0; i < plaintext_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, plaintext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] + key[j % KEY_LENGTH];
        }

        strncat(ciphertext, block, BLOCK_SIZE);
    }
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int ciphertext_length = strlen(ciphertext);
    int plaintext_length = ciphertext_length - 1; // subtract 1 for null terminator

    for (int i = 0; i < ciphertext_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, ciphertext + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            block[j] = block[j] - key[j % KEY_LENGTH];
        }

        strncat(plaintext, block, BLOCK_SIZE);
    }
}

int main() {
    char plaintext[1000] = "This is a secret message that needs to be encrypted!";
    char key[KEY_LENGTH] = "";
    char ciphertext[1000] = "";

    generate_key(key);

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Key: %s\n", key);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[1000] = "";

    decrypt(ciphertext, key, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}