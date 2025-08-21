//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 16

// S-Box substitution values
const uint8_t S_BOX[256] = {
    // A predefined S-Box for substitution (custom values for demo purposes)
    0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5,
    // ... full S-Box values here ...
};

// XOR two blocks
void xor_blocks(uint8_t *a, const uint8_t *b) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        a[i] ^= b[i];
    }
}

// Simple shift rows transformation
void shift_rows(uint8_t *state) {
    uint8_t temp[BLOCK_SIZE];
    // Rotate rows; 1st row remains the same, 2nd row shifts by 1, etc.
    temp[0] = state[0]; temp[1] = state[5]; temp[2] = state[10]; temp[3] = state[15];
    temp[4] = state[4]; temp[5] = state[9]; temp[6] = state[14]; temp[7] = state[1];
    temp[8] = state[8]; temp[9] = state[13]; temp[10] = state[2]; temp[11] = state[7];
    temp[12] = state[12]; temp[13] = state[1]; temp[14] = state[6]; temp[15] = state[11];
    memcpy(state, temp, BLOCK_SIZE);
}

// The substitution step using the S-Box
void sub_bytes(uint8_t *state) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        state[i] = S_BOX[state[i]];
    }
}

// Encryption routine using a simple form of substitution-permutation
void encrypt_block(uint8_t *block) {
    // Initial round
    sub_bytes(block);
    shift_rows(block);
    // A simple round which could be expanded for more complex encryption
}

// Main encrypt function data handler
void encrypt(uint8_t *plaintext, int length) {
    for (int i = 0; i < length; i += BLOCK_SIZE) {
        encrypt_block(&plaintext[i]);
    }
}

// Utility function to print blocks in hex
void print_block(const uint8_t *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X", block[i]);
    }
    printf("\n");
}

void generate_key(uint8_t *key) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

int main() {
    srand((unsigned int)time(NULL));

    uint8_t key[BLOCK_SIZE];
    generate_key(key);

    printf("Generated Key: ");
    print_block(key);

    char message[64];
    printf("Enter the message to encrypt (max 64 chars): ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove the newline character

    int length = strlen(message);
    if (length%BLOCK_SIZE != 0) {
        length += BLOCK_SIZE - (length % BLOCK_SIZE); // Pad to nearest block size
    }

    uint8_t *data = (uint8_t*)malloc(length);
    memset(data, 0, length); // Initialize the buffer with zeros
    memcpy(data, message, strlen(message)); // Copy the input message

    printf("\nOriginal Message: %s\n", message);
    printf("Encrypted Message: ");
    encrypt(data, length);

    for (int i = 0; i < length; i += BLOCK_SIZE) {
        print_block(&data[i]); // Print each block
    }

    free(data);
    return 0;
}