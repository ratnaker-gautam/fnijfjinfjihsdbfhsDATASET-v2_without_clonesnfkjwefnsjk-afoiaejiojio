//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 32
#define BLOCK_SIZE 16
#define NUM_ROUNDS 10

typedef unsigned char byte;

void xor_blocks(byte *a, byte *b, byte *out, int len) {
    for (int i = 0; i < len; i++) {
        out[i] = a[i] ^ b[i];
    }
}

void rotate_left(byte *a, int len, int shift) {
    byte temp[len];
    memcpy(temp, a, len);
    for (int i = 0; i < len; i++) {
        a[i] = temp[(i + shift) % len];
    }
}

void sbox(byte *a, int len) {
    static const byte sbox_table[16] = {
        0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5,
        0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76
    };
    for (int i = 0; i < len; i++) {
        a[i] = sbox_table[a[i] >> 4] << 4 | sbox_table[a[i] & 0xf];
    }
}

void mix_columns(byte *a, int len) {
    static const byte mix_columns_table[16] = {
        0x02, 0x03, 0x01, 0x01,
        0x01, 0x02, 0x03, 0x01,
        0x01, 0x01, 0x02, 0x03,
        0x03, 0x01, 0x01, 0x02
    };
    byte temp[len];
    for (int i = 0; i < len; i++) {
        temp[i] = a[i];
    }
    for (int i = 0; i < len; i++) {
        a[i] = 0;
        for (int j = 0; j < len; j++) {
            a[i] ^= mix_columns_table[(j << 2) | i] * temp[j];
        }
    }
}

void add_round_key(byte *a, byte *k, int len) {
    for (int i = 0; i < len; i++) {
        a[i] ^= k[i];
    }
}

void key_schedule(byte *key, byte *round_keys) {
    byte temp[KEY_SIZE];
    memcpy(temp, key, KEY_SIZE);
    for (int i = 0; i < NUM_ROUNDS; i++) {
        // RotWord
        rotate_left(temp + 4, 4, 1);
        // SubWord
        sbox(temp + 4, 4);
        // Rcon
        temp[0] ^= 0x8d;
        for (int j = 1; j < 4; j++) {
            temp[j] = 0;
        }
        // AddRoundKey
        memcpy(round_keys + (i * KEY_SIZE), temp, KEY_SIZE);
        // KeyExpansion
        for (int j = 0; j < KEY_SIZE; j++) {
            temp[j] ^= round_keys[(i * KEY_SIZE) + j];
        }
    }
}

void encrypt_block(byte *plaintext, byte *ciphertext, byte *key) {
    byte round_keys[NUM_ROUNDS * KEY_SIZE];
    key_schedule(key, round_keys);

    memcpy(ciphertext, plaintext, BLOCK_SIZE);
    add_round_key(ciphertext, round_keys, BLOCK_SIZE);

    for (int i = 1; i < NUM_ROUNDS; i++) {
        sbox(ciphertext, BLOCK_SIZE);
        mix_columns(ciphertext, BLOCK_SIZE);
        add_round_key(ciphertext, round_keys + (i * KEY_SIZE), BLOCK_SIZE);
    }

    sbox(ciphertext, BLOCK_SIZE);
    add_round_key(ciphertext, round_keys + (NUM_ROUNDS * KEY_SIZE), BLOCK_SIZE);
}

int main() {
    byte key[] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f
    };

    byte plaintext[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };

    byte ciphertext[BLOCK_SIZE];

    encrypt_block(plaintext, ciphertext, key);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x", ciphertext[i]);
    }
    printf("\n");

    return 0;
}