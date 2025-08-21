//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void generate_key(char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *message, char *key, char *ciphertext) {
    int message_length = strlen(message);
    int ciphertext_length = message_length + 1;
    ciphertext[ciphertext_length - 1] = '\0';

    for (int i = 0; i < message_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, &message[i], BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext[i + j] = block[j] ^ key[j];
        }
    }
}

void decrypt(char *ciphertext, char *key, char *message) {
    int ciphertext_length = strlen(ciphertext);
    int message_length = ciphertext_length - 1;

    for (int i = 0; i < message_length; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE];
        strncpy(block, &ciphertext[i], BLOCK_SIZE);
        for (int j = 0; j < BLOCK_SIZE; j++) {
            message[i + j] = block[j] ^ key[j];
        }
    }
}

int main() {
    char message[100] = "Hello, World!";
    char key[KEY_LENGTH] = {0};
    char ciphertext[100] = {0};

    generate_key(key);

    printf("Message: %s\n", message);
    printf("Key: ");
    for (int i = 0; i < KEY_LENGTH; i++) {
        printf("%d ", key[i]);
    }
    printf("\n");

    encrypt(message, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, message);

    printf("Decrypted Message: %s\n", message);

    return 0;
}