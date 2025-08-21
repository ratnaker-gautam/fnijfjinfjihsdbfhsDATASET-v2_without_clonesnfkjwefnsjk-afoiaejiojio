//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(unsigned char key[KEY_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt_block(unsigned char block[BLOCK_SIZE], unsigned char key[KEY_SIZE]) {
    int j = 0;
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] ^= key[j];
        j = (j + 1) % KEY_SIZE;
    }
}

void decrypt_block(unsigned char block[BLOCK_SIZE], unsigned char key[KEY_SIZE]) {
    int j = 0;
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] ^= key[j];
        j = (j + 1) % KEY_SIZE;
    }
}

int main() {
    unsigned char message[100] = "The world as we knew it is gone. Only ruins remain. But we survive. We fight. We hope.";
    unsigned char key[KEY_SIZE];

    generate_key(key);

    printf("Original message: %s\n", message);

    unsigned char encrypted_message[100];
    for (int i = 0; i < strlen(message); i += BLOCK_SIZE) {
        for (int j = 0; j < BLOCK_SIZE && i + j < strlen(message); j++) {
            encrypted_message[i + j] = message[i + j] ^ key[j];
        }
    }

    encrypted_message[strlen(message)] = '\0';

    printf("Encrypted message: %s\n", encrypted_message);

    unsigned char decrypted_message[100];
    for (int i = 0; i < strlen(encrypted_message); i += BLOCK_SIZE) {
        for (int j = 0; j < BLOCK_SIZE && i + j < strlen(encrypted_message); j++) {
            decrypted_message[i + j] = encrypted_message[i + j] ^ key[j];
        }
    }

    decrypted_message[strlen(encrypted_message)] = '\0';

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}