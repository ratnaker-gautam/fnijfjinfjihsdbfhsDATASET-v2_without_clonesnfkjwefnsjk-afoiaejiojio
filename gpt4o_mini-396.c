//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 32  // SHA256 outputs a 32 byte digest

// SHA256 function prototypes
void SHA256Transform(uint32_t state[8], const unsigned char data[]);
void SHA256Init(uint32_t state[8]);
void SHA256Update(uint32_t state[8], const unsigned char data[], size_t len);
void SHA256Final(uint32_t state[8], unsigned char hash[]);

// SHA256 Constant Table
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

// Initialize the SHA256 state
void SHA256Init(uint32_t state[8]) {
    state[0] = 0x6a09e667;
    state[1] = 0xbb67ae85;
    state[2] = 0x3c6ef372;
    state[3] = 0xa54ff53a;
    state[4] = 0x510e527f;
    state[5] = 0x9b05688c;
    state[6] = 0x1f83d9ab;
    state[7] = 0x5be0cd19;
}

// Right rotate function
uint32_t rightRotate(uint32_t value, unsigned int count) {
    return (value >> count) | (value << (32 - count));
}

// SHA256 transformation function
void SHA256Transform(uint32_t state[8], const unsigned char data[]) {
    uint32_t a, b, c, d, e, f, g, h, t1, t2, i;
    uint32_t m[64] = {0};
    
    // Prepare the message schedule
    for (i = 0; i < 16; ++i) {
        m[i] = (data[i * 4] << 24) |
               (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) |
               (data[i * 4 + 3]);
    }
    for (i = 16; i < 64; ++i) {
        m[i] = m[i - 16] + m[i - 7] + 
               rightRotate(m[i - 15], 7) + 
               rightRotate(m[i - 15], 18) + 
               (m[i - 15] >> 3);
    }

    // Initialize working variables
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];
    
    // The main loop
    for (i = 0; i < 64; ++i) {
        t1 = h + rightRotate(e, 6) + ((e & f) ^ (~e & g)) + k[i] + m[i];
        t2 = rightRotate(a, 2) + ((a & b) ^ (a & c) ^ (b & c));
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }

    // Add the compressed values to the current hash value
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

// Update the SHA256 state with new data
void SHA256Update(uint32_t state[8], const unsigned char data[], size_t len) {
    size_t i, j = 0;
    unsigned char buffer[64];
    
    while (len > 0) {
        size_t left = len < 64 - j ? len : 64 - j;
        memcpy(buffer + j, data, left);
        j += left;
        data += left;
        len -= left;

        if (j == 64) {
            SHA256Transform(state, buffer);
            j = 0;
        }
    }
}

// Finish processing and return the hash
void SHA256Final(uint32_t state[8], unsigned char hash[]) {
    unsigned char buffer[64] = {0};
    buffer[0] = 0x80; // Append a single '1' bit and zeroes
    size_t len = 8 * SHA256_BLOCK_SIZE; // Message length in bits
    SHA256Update(state, buffer, 1 + (55 - len % 64) % 64); // Padding
    
    // Append the length of the message
    for (int i = 0; i < 8; ++i) {
        buffer[i] = (len >> (56 - i * 8)) & 0xff;
    }
    SHA256Update(state, buffer, 8); // Finalize the hash

    // Output the final hash value
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        hash[i] = (state[i / 4] >> (24 - (i % 4) * 8)) & 0xff;
    }
}

// Main program to test SHA-256 implementation
int main() {
    uint32_t state[8];
    unsigned char hash[SHA256_BLOCK_SIZE];
    char input[256];

    printf("Enter a string to hash: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    SHA256Init(state);
    SHA256Update(state, (unsigned char*)input, strlen(input));
    SHA256Final(state, hash);

    printf("SHA-256 hash: ");
    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");

    return 0;
}