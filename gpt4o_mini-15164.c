//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#define BLOCK_SIZE 16
#define KEY_SIZE 16
#define NUM_ROUNDS 10

static const uint8_t S_BOX[256] = {
    // populate with S-box values
    // This is just a placeholder for simplicity
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, // 0-8
    // ...
    0x16, 0x1f, 0x45, 0x55, 0x72, 0x93, 0x87, 0x9a // 248-255
};

static const uint8_t R_CON[10] = {
    0x01, 0x02, 0x04, 0x08, 0x10, 
    0x20, 0x40, 0x80, 0x1b, 0x36
};

void print_bytes(const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void key_expansion(const uint8_t *key, uint8_t expanded_keys[NUM_ROUNDS + 1][KEY_SIZE]) {
    memcpy(expanded_keys[0], key, KEY_SIZE);
    for (int i = 1; i <= NUM_ROUNDS; i++) {
        uint8_t temp[4];
        memcpy(temp, expanded_keys[i - 1] + (KEY_SIZE - 4), 4);
        uint8_t t = temp[0];
        temp[0] = S_BOX[temp[1]] ^ R_CON[i - 1];
        temp[1] = S_BOX[temp[2]];
        temp[2] = S_BOX[temp[3]];
        temp[3] = S_BOX[t];

        for (int j = 0; j < KEY_SIZE; j++) {
            expanded_keys[i][j] = expanded_keys[i - 1][j] ^ temp[j % 4];
        }
    }
}

void add_round_key(uint8_t *state, const uint8_t *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        state[i] ^= key[i];
    }
}

void sub_bytes(uint8_t *state) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        state[i] = S_BOX[state[i]];
    }
}

void shift_rows(uint8_t *state) {
    uint8_t temp[BLOCK_SIZE];
    // 1st row: no change
    // 2nd row: shift 1
    temp[1] = state[5];
    temp[5] = state[1];
    temp[0] = state[0];
    temp[2] = state[2];
    temp[3] = state[3];
    temp[4] = state[4];
    temp[6] = state[6];
    temp[7] = state[7];
    temp[8] = state[8];
    temp[9] = state[9];
    temp[10] = state[10];
    temp[11] = state[11];
    temp[12] = state[12];
    temp[13] = state[13];
    temp[14] = state[14];
    temp[15] = state[15];
    memcpy(state, temp, BLOCK_SIZE);
}

void encrypt_block(uint8_t *data, const uint8_t *key) {
    uint8_t state[BLOCK_SIZE];
    memcpy(state, data, BLOCK_SIZE);
    
    uint8_t expanded_keys[NUM_ROUNDS + 1][KEY_SIZE];
    key_expansion(key, expanded_keys);
    
    add_round_key(state, expanded_keys[0]);

    for (int round = 1; round <= NUM_ROUNDS; round++) {
        sub_bytes(state);
        shift_rows(state);
        if (round < NUM_ROUNDS) {
            // Mix columns (omitted for simplicity)
        }
        add_round_key(state, expanded_keys[round]);
    }

    memcpy(data, state, BLOCK_SIZE);
}

int main() {
    uint8_t key[KEY_SIZE] = "thisisaverysecret";
    uint8_t data[BLOCK_SIZE] = "SecretDataBlock!";
    
    printf("Original Data: ");
    print_bytes(data, BLOCK_SIZE);
    
    encrypt_block(data, key);
    
    printf("Encrypted Data: ");
    print_bytes(data, BLOCK_SIZE);
    
    return 0;
}