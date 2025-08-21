//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define CHUNK_SIZE 64

void sha256_transform(uint32_t state[8], const uint8_t *chunk) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = (chunk[4 * i] << 24) | (chunk[4 * i + 1] << 16) | (chunk[4 * i + 2] << 8) | chunk[4 * i + 3];
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = (w[i - 15] >> 7) | (w[i - 15] << 25);
        uint32_t s1 = (w[i - 2] >> 17) | (w[i - 2] << 15);
        w[i] = (w[i - 16] + s0 + w[i - 7] + s1) & 0xffffffff;
    }
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3], e = state[4], f = state[5], g = state[6], h = state[7];
    for (int i = 0; i < 64; i++) {
        uint32_t s1 = (e >> 6) | (e << 26);
        uint32_t ch = (e & f) ^ (~e & g);
        uint32_t temp1 = h + s1 + ch + w[i] + 0x428a2f98;
        uint32_t s0 = (a >> 2) | (a << 30);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t temp2 = s0 + maj;
        h = g;
        g = f;
        f = e;
        e = d + temp1;
        d = c;
        c = b;
        b = a;
        a = temp1 + temp2;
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

void sha256(const uint8_t *message, size_t length, uint8_t *digest) {
    uint32_t state[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    uint8_t padded[length + 1 + 8];
    memcpy(padded, message, length);
    padded[length] = 0x80;
    uint64_t bit_length = length * 8;
    for (int i = length + 1; i < length + 1 + 8; i++) {
        padded[i] = (bit_length >> (8 * (7 - (i - length - 1)))) & 0xff;
    }
    for (int i = 0; i < (length + 1 + 8) / CHUNK_SIZE; i++) {
        sha256_transform(state, padded + i * CHUNK_SIZE);
    }
    for (int i = 0; i < 8; i++) {
        digest[4 * i] = (state[i] >> 24) & 0xff;
        digest[4 * i + 1] = (state[i] >> 16) & 0xff;
        digest[4 * i + 2] = (state[i] >> 8) & 0xff;
        digest[4 * i + 3] = state[i] & 0xff;
    }
}

int main() {
    const char *message = "Hello, world!";
    uint8_t digest[32];
    sha256((const uint8_t *)message, strlen(message), digest);
    for (int i = 0; i < 32; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");
    return 0;
}