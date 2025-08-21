//Falcon-180B DATASET v1.0 Category: Encryption ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

void encrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char *encrypted_message = (char *) malloc(message_length + 1);
    int i, j;

    for (i = 0, j = 0; i < message_length; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncat(block, &message[i], BLOCK_SIZE);
        encrypt_block(block, key);
        strncat(encrypted_message, block, BLOCK_SIZE);
    }

    encrypted_message[message_length] = '\0';
    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char *message, char *key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char *decrypted_message = (char *) malloc(message_length + 1);
    int i, j;

    for (i = 0, j = 0; i < message_length; i += BLOCK_SIZE, j += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncat(block, &message[i], BLOCK_SIZE);
        decrypt_block(block, key);
        strncat(decrypted_message, block, BLOCK_SIZE);
    }

    decrypted_message[message_length] = '\0';
    printf("Decrypted message: %s\n", decrypted_message);
}

void encrypt_block(char *block, char *key) {
    int i, j;

    for (i = 0, j = 0; i < BLOCK_SIZE; i++, j++) {
        if (j == KEY_LENGTH) {
            j = 0;
        }

        block[i] = block[i] ^ key[j];
    }
}

void decrypt_block(char *block, char *key) {
    int i, j;

    for (i = 0, j = 0; i < BLOCK_SIZE; i++, j++) {
        if (j == KEY_LENGTH) {
            j = 0;
        }

        block[i] = block[i] ^ key[j];
    }
}

int main() {
    char message[100] = "Hello, world!";
    char key[KEY_LENGTH] = "secretkey1234";

    encrypt(message, key);
    decrypt(message, key);

    return 0;
}