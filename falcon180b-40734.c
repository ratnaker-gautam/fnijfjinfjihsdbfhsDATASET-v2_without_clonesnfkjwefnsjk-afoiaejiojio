//Falcon-180B DATASET v1.0 Category: Encryption ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 16

void encrypt(char* input, char* key, char* output) {
    int i, j, k;
    char state[16];
    char buffer[16];
    char round_key[16];
    memset(state, 0, sizeof(state));
    memset(buffer, 0, sizeof(buffer));
    for (i = 0; i < KEY_SIZE; i++) {
        state[i] = key[i];
    }
    for (i = 0; i < ROUNDS; i++) {
        for (j = 0; j < KEY_SIZE; j++) {
            round_key[j] = state[j] ^ ((i * 0x101) % 256);
        }
        memcpy(buffer, input, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            output[j] = buffer[j] ^ round_key[j];
        }
        memcpy(state, output, BLOCK_SIZE);
    }
}

void decrypt(char* input, char* key, char* output) {
    int i, j, k;
    char state[16];
    char buffer[16];
    char round_key[16];
    memset(state, 0, sizeof(state));
    memset(buffer, 0, sizeof(buffer));
    for (i = 0; i < KEY_SIZE; i++) {
        state[i] = key[i];
    }
    for (i = ROUNDS - 1; i >= 0; i--) {
        for (j = 0; j < KEY_SIZE; j++) {
            round_key[j] = state[j] ^ ((i * 0x101) % 256);
        }
        memcpy(buffer, input, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            output[j] = buffer[j] ^ round_key[j];
        }
        memcpy(state, buffer, BLOCK_SIZE);
    }
}

int main() {
    char input[16] = "Hello World!";
    char key[16] = "This is a secret key";
    char output[16];
    char decrypted[16];
    encrypt(input, key, output);
    printf("Encrypted: %s\n", output);
    decrypt(output, key, decrypted);
    printf("Decrypted: %s\n", decrypted);
    return 0;
}