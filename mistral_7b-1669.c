//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8
#define ROTATION_KEY 13

typedef struct {
    char key[KEY_LENGTH];
    char iv[BLOCK_SIZE];
} apocalypse_key;

void apocalypse_encrypt(char *plaintext, char *key, char *iv) {
    char round_key[KEY_LENGTH];
    char subkey[BLOCK_SIZE];
    char left_block[BLOCK_SIZE];
    char right_block[BLOCK_SIZE];
    char temp;

    memcpy(round_key, key, KEY_LENGTH);
    memcpy(subkey, iv, BLOCK_SIZE);

    for (int i = 0; i < strlen(plaintext) / BLOCK_SIZE; i++) {
        strncpy(left_block, plaintext + i * BLOCK_SIZE, BLOCK_SIZE);
        strncpy(right_block, plaintext + (i + 1) * BLOCK_SIZE, BLOCK_SIZE);

        for (int j = 0; j < ROTATION_KEY; j++) {
            apocalypse_left_shift(round_key);
            apocalypse_xor(round_key, subkey);
        }

        for (int k = 0; k < BLOCK_SIZE; k++) {
            temp = left_block[k] ^ round_key[k];
            left_block[k] = right_block[k];
            right_block[k] = temp;
        }

        strncat(plaintext + i * BLOCK_SIZE, left_block, BLOCK_SIZE);
        strncat(plaintext + (i + 1) * BLOCK_SIZE, right_block, BLOCK_SIZE);

        apocalypse_left_shift(subkey);
    }
}

void apocalypse_left_shift(char *key) {
    char temp = key[0];

    for (int i = 0; i < KEY_LENGTH - 1; i++) {
        key[i] = key[i + 1];
    }

    key[KEY_LENGTH - 1] = temp;
}

void apocalypse_xor(char *key1, char *key2) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key1[i] ^= key2[i];
    }
}

void generate_key(apocalypse_key *key) {
    printf("Enter your apocalyptic encryption key (16 characters): ");
    scanf("%s", key->key);

    printf("Enter your apocalyptic initialization vector (8 characters): ");
    scanf("%s", key->iv);
}

int main() {
    char plaintext[100] = "1234567890abcdef";
    apocalypse_key key;

    generate_key(&key);
    apocalypse_encrypt(plaintext, key.key, key.iv);

    printf("\nOriginal text: %s\n", plaintext);
    printf("Encrypted text: %s\n", plaintext);

    return 0;
}