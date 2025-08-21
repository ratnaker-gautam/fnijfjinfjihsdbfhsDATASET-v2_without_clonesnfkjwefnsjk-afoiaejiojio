//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define KEY_LEN 16
#define BLOCK_LEN 64
#define ROUNDS 10000

void encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext) {
    int i, j;
    unsigned char state[4][4] = {{0}};
    unsigned char round_key[ROUNDS][KEY_LEN];

    for (i = 0; i < ROUNDS; i++) {
        for (j = 0; j < KEY_LEN; j++) {
            round_key[i][j] = key[j] ^ (i + 1);
        }
    }

    for (i = 0; i < BLOCK_LEN; i += KEY_LEN) {
        memcpy(state[0][0], plaintext + i, KEY_LEN);
        for (j = 1; j < 4; j++) {
            memcpy(state[j][0], plaintext + i + j * KEY_LEN, KEY_LEN);
        }

        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                state[j][i] ^= round_key[i % ROUNDS][j % KEY_LEN];
            }
        }

        for (j = 0; j < 4; j++) {
            memcpy(ciphertext + i + j * KEY_LEN, state[j][0], KEY_LEN);
        }
    }
}

void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext) {
    int i, j;
    unsigned char state[4][4] = {{0}};
    unsigned char round_key[ROUNDS][KEY_LEN];

    for (i = 0; i < ROUNDS; i++) {
        for (j = 0; j < KEY_LEN; j++) {
            round_key[i][j] = key[j] ^ (ROUNDS - i - 1);
        }
    }

    for (i = 0; i < BLOCK_LEN; i += KEY_LEN) {
        memcpy(state[0][0], ciphertext + i, KEY_LEN);
        for (j = 1; j < 4; j++) {
            memcpy(state[j][0], ciphertext + i + j * KEY_LEN, KEY_LEN);
        }

        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                state[j][i] ^= round_key[i % ROUNDS][j % KEY_LEN];
            }
        }

        for (j = 0; j < 4; j++) {
            memcpy(plaintext + i + j * KEY_LEN, state[j][0], KEY_LEN);
        }
    }
}

int main() {
    unsigned char plaintext[BLOCK_LEN] = "I love you with all my heart. ";
    unsigned char ciphertext[BLOCK_LEN] = {0};
    unsigned char key[KEY_LEN] = "our love is eternal. ";

    srand(time(NULL));
    for (int i = 0; i < KEY_LEN; i++) {
        key[i] ^= rand() % 256;
    }

    encrypt(plaintext, key, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Key:       %s\n", key);
    printf("Ciphertext: ");
    for (int i = 0; i < BLOCK_LEN; i++) {
        printf("%02X ", ciphertext[i]);
    }
    printf("\n");

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted plaintext: %s\n", plaintext);

    return 0;
}