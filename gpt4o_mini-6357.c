//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Constants for SHA-256
#define SHA256_BLOCK_SIZE 32  // SHA256 outputs a 32 byte hash
#define ROTATE_RIGHT(value, amount) (((value) >> (amount)) | ((value) << (32 - (amount))))

// SHA-256 Constants
static const uint32_t K[] = {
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

uint32_t h[8];

// Function to initialize the hash state
void sha256_init() {
    h[0] = 0x6a09e667;
    h[1] = 0xbb67ae85;
    h[2] = 0x3c6ef372;
    h[3] = 0xa54ff53a;
    h[4] = 0x510e527f;
    h[5] = 0x9b05688c;
    h[6] = 0x1f83d9ab;
    h[7] = 0x5be0cd19;
}

// Function to process a single 512-bit block
void sha256_transform(const uint8_t *data) {
    uint32_t W[64];
    uint32_t a, b, c, d, e, f, g, h_val;
    uint32_t T1, T2;
    
    // Message schedule
    for (int i = 0; i < 16; i++) {
        W[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) | (data[i * 4 + 2] << 8) | data[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        W[i] = W[i - 16] + (ROTATE_RIGHT(W[i - 15], 7) ^ ROTATE_RIGHT(W[i - 15], 18) ^ (W[i - 15] >> 3)) +
                    W[i - 7] + (ROTATE_RIGHT(W[i - 2], 17) ^ ROTATE_RIGHT(W[i - 2], 19) ^ (W[i - 2] >> 10));
    }

    // Initialize working variables
    a = h[0];
    b = h[1];
    c = h[2];
    d = h[3];
    e = h[4];
    f = h[5];
    g = h[6];
    h_val = h[7];

    // Compression function main loop
    for (int i = 0; i < 64; i++) {
        T1 = h_val + (ROTATE_RIGHT(e, 6) ^ ROTATE_RIGHT(e, 11) ^ ROTATE_RIGHT(e, 25)) + ((e & f) ^ ((~e) & g)) + K[i] + W[i];
        T2 = (ROTATE_RIGHT(a, 2) ^ ROTATE_RIGHT(a, 13) ^ ROTATE_RIGHT(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        
        h_val = g;
        g = f;
        f = e;
        e = d + T1;
        d = c;
        c = b;
        b = a;
        a = T1 + T2;
    }

    // Adding the compressed chunk to the current hash value
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += h_val;
}

// Function to finalize the hash and produce the final digest
void sha256_finalize(uint8_t digest[SHA256_BLOCK_SIZE]) {
    for (int i = 0; i < 8; i++) {
        digest[i * 4] = (h[i] >> 24) & 0xff;
        digest[i * 4 + 1] = (h[i] >> 16) & 0xff;
        digest[i * 4 + 2] = (h[i] >> 8) & 0xff;
        digest[i * 4 + 3] = h[i] & 0xff;
    }
}

// Main function to demonstrate hashing
int main() {
    const char *input = "Hello, World! This is an inquisitive example of implementing SHA-256 in C.";
    uint8_t digest[SHA256_BLOCK_SIZE];

    printf("Input: %s\n", input);
    
    sha256_init();
    sha256_transform((const uint8_t *)input);

    sha256_finalize(digest);

    printf("SHA-256 Digest: ");
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", digest[i]);
    }
    printf("\n");

    return 0;
}