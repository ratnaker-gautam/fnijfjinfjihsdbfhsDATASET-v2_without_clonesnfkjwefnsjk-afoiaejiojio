//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// SHA-256 constants
static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c48, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Right rotate function
uint32_t right_rotate(uint32_t value, uint32_t count) {
    return (value >> count) | (value << (32 - count));
}

// SHA-256 hash function
void sha256(const uint8_t *data, size_t len, uint8_t hash[32]) {
    uint32_t h[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    size_t padded_len = ((len + 8) / 64 + 1) * 64;
    uint8_t *padded_data = (uint8_t *)calloc(padded_len, 1);
    if (!padded_data) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    memcpy(padded_data, data, len);
    padded_data[len] = 0x80; // Append the '1' bit

    uint64_t bit_len = len * 8;
    memcpy(padded_data + padded_len - 8, &bit_len, 8);

    for (size_t i = 0; i < padded_len; i += 64) {
        uint32_t w[64] = {0};
        for (size_t j = 0; j < 16; ++j) {
            w[j] = (padded_data[i + j * 4] << 24) |
                   (padded_data[i + j * 4 + 1] << 16) |
                   (padded_data[i + j * 4 + 2] << 8) |
                   (padded_data[i + j * 4 + 3]);
        }

        for (size_t j = 16; j < 64; ++j) {
            w[j] = w[j - 16] + w[j - 7] +
                   right_rotate(w[j - 15], 7) +
                   right_rotate(w[j - 2], 17);
            w[j] = w[j] & 0xffffffff; // 32-bit overflow
        }

        uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        uint32_t e = h[4], f = h[5], g = h[6], h_val = h[7];

        for (size_t j = 0; j < 64; ++j) {
            uint32_t temp1 = h_val + right_rotate(e, 6) +
                             ((e & f) ^ ((~e) & g)) + k[j] + w[j];
            uint32_t temp2 = right_rotate(a, 2) +
                             ((a & b) ^ (a & c) ^ (b & c));

            h_val = g;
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
        h[7] += h_val;
    }

    free(padded_data);
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (h[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (h[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (h[i] >> 8) & 0xff;
        hash[i * 4 + 3] = h[i] & 0xff;
    }
}

// Helper function to print the hash
void print_hash(uint8_t hash[32]) {
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    const char *input = "Hello, World!";
    uint8_t hash[32];
    
    sha256((const uint8_t *)input, strlen(input), hash);
    printf("SHA-256 hash of '%s': ", input);
    print_hash(hash);
    
    return 0;
}