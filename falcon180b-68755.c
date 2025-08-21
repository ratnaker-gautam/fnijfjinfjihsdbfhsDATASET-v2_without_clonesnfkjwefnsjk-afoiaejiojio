//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 16
#define BLOCK_LENGTH 8
#define NUM_ROUNDS 4

typedef struct {
    char key[KEY_LENGTH];
    int numRounds;
} EncryptionConfig;

void generateRandomKey(char* key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[KEY_LENGTH - 1] = '\0';
}

void generateRandomMessage(char* message, int length) {
    for (int i = 0; i < length; i++) {
        message[i] = rand() % 26 + 'a';
    }
    message[length] = '\0';
}

void encryptBlock(char* block, EncryptionConfig* config) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        block[i] ^= config->key[i % KEY_LENGTH];
    }
}

void decryptBlock(char* block, EncryptionConfig* config) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        block[i] ^= config->key[i % KEY_LENGTH];
    }
}

void encryptMessage(char* message, EncryptionConfig* config) {
    int messageLength = strlen(message);
    int numBlocks = messageLength / BLOCK_LENGTH;
    if (messageLength % BLOCK_LENGTH!= 0) {
        numBlocks++;
    }
    for (int i = 0; i < numBlocks; i++) {
        encryptBlock(&message[i * BLOCK_LENGTH], config);
    }
}

void decryptMessage(char* message, EncryptionConfig* config) {
    int messageLength = strlen(message);
    int numBlocks = messageLength / BLOCK_LENGTH;
    if (messageLength % BLOCK_LENGTH!= 0) {
        numBlocks++;
    }
    for (int i = 0; i < numBlocks; i++) {
        decryptBlock(&message[i * BLOCK_LENGTH], config);
    }
}

int main() {
    EncryptionConfig config;
    generateRandomKey(config.key);
    config.numRounds = NUM_ROUNDS;

    char message[100];
    generateRandomMessage(message, strlen(message));

    printf("Original message: %s\n", message);

    encryptMessage(message, &config);
    printf("Encrypted message: %s\n", message);

    decryptMessage(message, &config);
    printf("Decrypted message: %s\n", message);

    return 0;
}