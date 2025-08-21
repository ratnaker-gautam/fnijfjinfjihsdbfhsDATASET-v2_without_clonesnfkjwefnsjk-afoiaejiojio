//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t word_t;
typedef uint8_t byte_t;

void rotate_left(word_t* word, int bits) {
    word_t carry = *word >> (32 - bits);
    *word <<= bits;
    *word |= carry;
}

void encrypt_message(word_t* message, word_t key) {
    word_t x, y, z;
    x = *message;
    y = key << 12;
    z = x << 19;
    x ^= y;
    rotate_left(&x, 7);
    y = x << 3;
    z |= y;
    x ^= z;
    rotate_left(&x, 14);
    *message = x ^ key;
}

void decrypt_message(word_t* message, word_t key) {
    word_t x, y, z;
    x = *message;
    y = key << 12;
    z = x << 19;
    x ^= y;
    rotate_left(&x, 14);
    y |= x << 3;
    z = x ^ y;
    x = z >> 7;
    rotate_left(&x, 19);
    *message = x ^ key;
}

void process_block(byte_t* input, word_t* message, word_t key) {
    int i;
    word_t word;
    for (i = 0; i < 4; i++) {
        word = 0;
        memcpy(&word, input, sizeof(word_t));
        encrypt_message(&word, key);
        message[i] = word;
        input += 4;
    }
}

void main() {
    byte_t input[16] = { 0 };
    word_t key = 0x1a2b3c4d;
    word_t message[4];
    int i;

    for (i = 0; i < 16; i++) {
        input[i] = i + 0x30;
    }

    process_block(input, message, key);

    for (i = 0; i < 4; i++) {
        printf("%x ", message[i]);
    }

    printf("\n");

    decrypt_message(message, key);

    for (i = 0; i < 4; i++) {
        printf("%x ", message[i]);
    }

    printf("\n");
}