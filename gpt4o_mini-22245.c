//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function to perform left rotation on a 32-bit word
uint32_t left_rotate(uint32_t value, int count) {
    return (value << count) | (value >> (32 - count));
}

// SHA-256 helper functions
uint32_t sha256_ch(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (~x & z);
}

uint32_t sha256_maj(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (x & z) ^ (y & z);
}

uint32_t sha256_sigma0(uint32_t x) {
    return left_rotate(x, 25) ^ left_rotate(x, 14) ^ (x >> 3);
}

uint32_t sha256_sigma1(uint32_t x) {
    return left_rotate(x, 15) ^ left_rotate(x, 13) ^ (x >> 10);
}

uint32_t sha256_sigma2(uint32_t x) {
    return left_rotate(x, 30) ^ left_rotate(x, 19) ^ (x >> 10);
}

uint32_t sha256_sigma3(uint32_t x) {
    return left_rotate(x, 26) ^ left_rotate(x, 21) ^ (x >> 7);
}

// Constants defined in the SHA-256 standard
const uint32_t K[64] = {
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
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

// Structure to hold the SHA-256 context
typedef struct {
    uint32_t state[8];
    uint64_t count;
    uint8_t buffer[64];
} SHA256_CTX;

// Function to initialize the SHA-256 context
void sha256_init(SHA256_CTX* context) {
    context->count = 0;
    context->state[0] = 0x6a09e667;
    context->state[1] = 0xbb67ae85;
    context->state[2] = 0x3c6ef372;
    context->state[3] = 0xa54ff53a;
    context->state[4] = 0x510e527f;
    context->state[5] = 0x9b05688c;
    context->state[6] = 0x1f83d9ab;
    context->state[7] = 0x5be0cd19;
}

// Function to process a single 512-bit chunk
void sha256_transform(SHA256_CTX* context, const uint8_t data[]) {
    uint32_t m[64];
    uint32_t a, b, c, d, e, f, g, h;

    for (int i = 0; i < 16; i++) {
        m[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | data[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        m[i] = sha256_sigma1(m[i - 2]) + m[i - 7] + 
                sha256_sigma0(m[i - 15]) + m[i - 16];
    }

    a = context->state[0];
    b = context->state[1];
    c = context->state[2];
    d = context->state[3];
    e = context->state[4];
    f = context->state[5];
    g = context->state[6];
    h = context->state[7];

    for (int i = 0; i < 64; i++) {
        uint32_t t1 = h + sha256_sigma3(e) + sha256_ch(e, f, g) + K[i] + m[i];
        uint32_t t2 = sha256_sigma2(a) + sha256_maj(a, b, c);
        h = g; 
        g = f; 
        f = e; 
        e = d + t1;
        d = c; 
        c = b; 
        b = a; 
        a = t1 + t2;
    }

    context->state[0] += a;
    context->state[1] += b;
    context->state[2] += c;
    context->state[3] += d;
    context->state[4] += e;
    context->state[5] += f;
    context->state[6] += g;
    context->state[7] += h;
}

// Function to update the SHA-256 context with new data
void sha256_update(SHA256_CTX* context, const uint8_t* data, size_t len) {
    size_t index = context->count / 8 % 64;
    context->count += len * 8;
    size_t part_len = 64 - index;

    if (len >= part_len) {
        memcpy(&context->buffer[index], data, part_len);
        sha256_transform(context, context->buffer);
        for (size_t i = part_len; i + 63 < len; i += 64) {
            sha256_transform(context, &data[i]);
        }
        index = 0;
    } else {
        index = 0;
    }
    memcpy(&context->buffer[index], &data[len - part_len], len % 64);
}

// Function to finalize the SHA-256 context and produce the hash
void sha256_final(SHA256_CTX* context, uint8_t hash[32]) {
    uint8_t padding[64] = {0x80}; // Padding starts with a single '1' bit
    uint64_t bits = context->count;

    // Padding the data
    size_t index = context->count / 8 % 64;
    size_t pad_len = (index < 56) ? (56 - index) : (120 - index); // 56 bytes for length and 8 bytes for the count
    
    sha256_update(context, padding, pad_len);
    
    // Append the length in bits
    for (int i = 0; i < 8; i++) {
        padding[i + 56] = (bits >> (56 - i * 8)) & 0xff;
    }
    sha256_update(context, padding, 8);

    // Produce the final hash
    for (int i = 0; i < 8; i++) {
        hash[i * 4] = (context->state[i] >> 24) & 0xff;
        hash[i * 4 + 1] = (context->state[i] >> 16) & 0xff;
        hash[i * 4 + 2] = (context->state[i] >> 8) & 0xff;
        hash[i * 4 + 3] = context->state[i] & 0xff;
    }
}

// Main function to demonstrate SHA-256 hashing
int main() {
    SHA256_CTX ctx;
    uint8_t hash[32];
    const char* input = "Hello, world! This is a test for SHA-256.";

    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t*)input, strlen(input));
    sha256_final(&ctx, hash);

    // Print the hash in hexadecimal format
    printf("SHA-256(\"%s\") = ", input);
    for (int i = 0; i < 32; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}