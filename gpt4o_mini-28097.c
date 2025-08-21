//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32 // Size of the hash output (256 bits)
#define BLOCK_SIZE 64 // Size of the block in bytes

// Function to perform bitwise left rotation
unsigned int rotate_left(unsigned int value, unsigned int amount) {
    return (value << amount) | (value >> (32 - amount));
}

// Simple F function used in hash computation
unsigned int F(unsigned int x, unsigned int y, unsigned int z) {
    return (x & y) | (~x & z);
}

// SHA-like hash function with creative twist
void simple_hash(const char *input, unsigned char output[HASH_SIZE]) {
    unsigned int h[8] = {
        0x6A09E667, 0xBB67AE85, 0x3C6EF372, 0xA54FF53A,
        0x510E527F, 0x9B05688C, 0x1F83D9AB, 0x5BE0CD19
    };
    
    unsigned char block[BLOCK_SIZE];
    size_t input_length = strlen(input);
    size_t total_blocks = (input_length + 1 + 8 + BLOCK_SIZE - 1) / BLOCK_SIZE;
    
    for (size_t i = 0; i < total_blocks; i++) {
        memset(block, 0, BLOCK_SIZE);
        size_t block_offset = i * BLOCK_SIZE;
        size_t bytes_to_copy = block_offset + BLOCK_SIZE > input_length ? input_length - block_offset : BLOCK_SIZE;
        
        if (block_offset < input_length) {
            memcpy(block, input + block_offset, bytes_to_copy);
        }

        if (block_offset + BLOCK_SIZE >= input_length) {
            block[bytes_to_copy] = 0x80; // Append a single '1' bit
            if (bytes_to_copy >= 56) {
                // Fill the rest with zeros and hash
                for (size_t j = bytes_to_copy + 1; j < BLOCK_SIZE; j++) {
                    block[j] = 0x00;
                }
                // Hash the block before adding the length
                for (int j = 0; j < BLOCK_SIZE; j += 4) {
                    unsigned int w = (block[j] << 24) | (block[j + 1] << 16) | (block[j + 2] << 8) | (block[j + 3]);
                    for (int k = 0; k < 8; k++) {
                        w = rotate_left(w, 13) + h[k];
                    }
                    for (int k = 0; k < 8; k++) {
                        h[k] += w;
                    }
                }
                memset(block, 0, BLOCK_SIZE);
            }
            // Append length in bits
            unsigned long long length_bits = input_length * 8;
            block[BLOCK_SIZE - 8] = (length_bits >> 56) & 0xFF;
            block[BLOCK_SIZE - 7] = (length_bits >> 48) & 0xFF;
            block[BLOCK_SIZE - 6] = (length_bits >> 40) & 0xFF;
            block[BLOCK_SIZE - 5] = (length_bits >> 32) & 0xFF;
            block[BLOCK_SIZE - 4] = (length_bits >> 24) & 0xFF;
            block[BLOCK_SIZE - 3] = (length_bits >> 16) & 0xFF;
            block[BLOCK_SIZE - 2] = (length_bits >> 8) & 0xFF;
            block[BLOCK_SIZE - 1] = (length_bits & 0xFF);
        }

        // Hash the current block
        for (int j = 0; j < BLOCK_SIZE; j += 4) {
            unsigned int w = (block[j] << 24) | (block[j + 1] << 16) | (block[j + 2] << 8) | (block[j + 3]);
            for (int k = 0; k < 8; k++) {
                w = rotate_left(w, 13) + h[k];
            }
            for (int k = 0; k < 8; k++) {
                h[k] += w;
            }
        }
    }

    // Copy hash to output
    for (int i = 0; i < 8; i++) {
        output[i * 4] = (h[i] >> 24) & 0xFF;
        output[i * 4 + 1] = (h[i] >> 16) & 0xFF;
        output[i * 4 + 2] = (h[i] >> 8) & 0xFF;
        output[i * 4 + 3] = h[i] & 0xFF;
    }
}

// Function to print the hash in hex format
void print_hash(unsigned char hash[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

// Main function
int main() {
    const char *input = "Hello OpenAI! Let's hash this message creatively.";
    unsigned char output[HASH_SIZE];

    simple_hash(input, output);
    printf("Input: %s\n", input);
    printf("Hash: ");
    print_hash(output);

    return 0;
}