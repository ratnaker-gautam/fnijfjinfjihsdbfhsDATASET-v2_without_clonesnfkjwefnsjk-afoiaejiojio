//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 32

// SHA256 specific constants
static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b9643c, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Function to right rotate the bits
uint32_t right_rotate(uint32_t value, uint32_t amount) {
    return (value >> amount) | (value << (32 - amount));
}

// Function to calculate SHA256 hash
void sha256(const uint8_t *data, size_t length, uint8_t hash[HASH_SIZE]) {
    uint32_t h[] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    
    uint8_t padded_data[BLOCK_SIZE * ((length + 8 + BLOCK_SIZE) / BLOCK_SIZE + 1)];
    memset(padded_data, 0, sizeof(padded_data));

    // Copy data into the padded buffer
    memcpy(padded_data, data, length);
    
    // Append the bit '1' to the input
    padded_data[length] = 0x80;
    
    // Append length in bits
    size_t bit_length = length * 8;
    memcpy(padded_data + (BLOCK_SIZE * ((length + 8 + BLOCK_SIZE) / BLOCK_SIZE)), &bit_length, sizeof(bit_length));

    // Process the message in successive 512-bit chunks
    size_t total_chunks = (length + 8 + BLOCK_SIZE) / BLOCK_SIZE;
    for (size_t i = 0; i < total_chunks; ++i) {
        uint32_t w[64] = {0};
        for (size_t j = 0; j < 16; ++j) {
            w[j] = (padded_data[i * BLOCK_SIZE + j * 4] << 24) |
                   (padded_data[i * BLOCK_SIZE + j * 4 + 1] << 16) |
                   (padded_data[i * BLOCK_SIZE + j * 4 + 2] << 8) |
                   (padded_data[i * BLOCK_SIZE + j * 4 + 3]);
        }
        for (size_t j = 16; j < 64; ++j) {
            w[j] = w[j - 16] + w[j - 7] + 
                   right_rotate(w[j - 15], 7) + 
                   right_rotate(w[j - 2], 17);
        }

        uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        uint32_t e = h[4], f = h[5], g = h[6], h0 = h[7];

        for (size_t j = 0; j < 64; ++j) {
            uint32_t temp1 = h0 + right_rotate(e, 6) + 
                             ((e & f) ^ (~e & g)) + k[j] + w[j];
            uint32_t temp2 = right_rotate(a, 2) + 
                             ((a & b) ^ (a & c) ^ (b & c));

            h0 = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += h0;
    }

    // Produce the final hash value
    for (size_t i = 0; i < 8; ++i) {
        hash[i * 4] = (h[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (h[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (h[i] >> 8) & 0xff;
        hash[i * 4 + 3] = h[i] & 0xff;
    }
}

// Function to print the hash in hex format
void print_hash(const uint8_t hash[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; ++i) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <string to hash>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input = argv[1];
    size_t input_length = strlen(input);

    uint8_t hash[HASH_SIZE];
    sha256((const uint8_t *)input, input_length, hash);

    printf("SHA256 hash of '%s': ", input);
    print_hash(hash);

    return EXIT_SUCCESS;
}