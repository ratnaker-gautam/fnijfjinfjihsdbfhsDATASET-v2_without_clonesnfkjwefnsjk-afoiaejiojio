//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for SHA-256
#define SHA256_BLOCK_SIZE 32
#define SHA256_ROUND_COUNT 64

// SHA-256 constants
static const uint32_t K[SHA256_ROUND_COUNT] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7c9a,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Function to rotate right
uint32_t rotr(uint32_t value, uint32_t amount) {
    return (value >> amount) | (value << (32 - amount));
}

// SHA-256 transform function
void sha256_transform(uint32_t state[8], const uint8_t data[64]) {
    uint32_t a, b, c, d, e, f, g, h, i, j, t1, t2;
    uint32_t m[64];

    for (i = 0; i < 16; ++i) {
        m[i] = ((uint32_t)data[i * 4] << 24) |
               ((uint32_t)data[i * 4 + 1] << 16) |
               ((uint32_t)data[i * 4 + 2] << 8) |
               ((uint32_t)data[i * 4 + 3]);
    }

    for (i = 16; i < 64; ++i) {
        m[i] = rotr(m[i - 2], 17) ^ rotr(m[i - 2], 19) ^ (m[i - 2] >> 10) +
                   m[i - 7] +
                   rotr(m[i - 15], 7) ^ rotr(m[i - 15], 18) ^ (m[i - 15] >> 3) +
                   m[i - 16];
    }

    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];

    for (i = 0; i < SHA256_ROUND_COUNT; ++i) {
        t1 = h + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + K[i] + m[i];
        t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        h = g; 
        g = f;
        f = e;
        e = d + t1;
        d = c; 
        c = b; 
        b = a; 
        a = t1 + t2;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

// Function to compute SHA-256 hash
void sha256(const uint8_t *data, size_t len, uint8_t hash[SHA256_BLOCK_SIZE]) {
    uint32_t state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    uint8_t buffer[64] = {0};
    size_t i, j;

    for (i = 0; i + 64 <= len; i += 64) {
        sha256_transform(state, data + i);
    }

    size_t remaining = len - i;
    memcpy(buffer, data + i, remaining);
  
    // Padding the input
    buffer[remaining] = 0x80;
    if (remaining >= 56) {
        memset(buffer + remaining + 1, 0, 63 - remaining);
        sha256_transform(state, buffer);
        memset(buffer, 0, 56);
    } else {
        memset(buffer + remaining + 1, 0, 56 - remaining - 1);
    }

    uint64_t bit_len = len * 8;
    buffer[56] = (bit_len >> 56) & 0xff;
    buffer[57] = (bit_len >> 48) & 0xff;
    buffer[58] = (bit_len >> 40) & 0xff;
    buffer[59] = (bit_len >> 32) & 0xff;
    buffer[60] = (bit_len >> 24) & 0xff;
    buffer[61] = (bit_len >> 16) & 0xff;
    buffer[62] = (bit_len >> 8) & 0xff;
    buffer[63] = bit_len & 0xff;
    
    sha256_transform(state, buffer);

    for (i = 0; i < 8; ++i) {
        hash[i * 4] = (state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = state[i] & 0xff;
    }
}

int main() {
    const char *input;
    uint8_t hash[SHA256_BLOCK_SIZE];
    
    input = "Hello, World!";
    sha256((const uint8_t *)input, strlen(input), hash);

    printf("Input: %s\nSHA-256 Hash: ", input);
    
    for (size_t i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}