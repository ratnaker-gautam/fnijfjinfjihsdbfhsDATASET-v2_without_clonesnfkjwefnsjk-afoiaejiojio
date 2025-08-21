//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 32

typedef unsigned char BYTE;
typedef unsigned int WORD;

struct SHA256Context {
    WORD state[8]; // state (ABCDE...)
    WORD count[2]; // bit count (low, high)
    BYTE buffer[BLOCK_SIZE]; // input buffer
};

// Function prototypes
void sha256_init(struct SHA256Context *context);
void sha256_update(struct SHA256Context *context, const BYTE *data, size_t len);
void sha256_final(struct SHA256Context *context, BYTE hash[HASH_SIZE]);
void sha256_transform(struct SHA256Context *context, const BYTE data[BLOCK_SIZE]);

// Constants for SHA-256
static const WORD k[64] = {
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

// Function to initialize the SHA256 context
void sha256_init(struct SHA256Context *context) {
    context->count[0] = 0;
    context->count[1] = 0;
    
    context->state[0] = 0x6a09e667;
    context->state[1] = 0xbb67ae85;
    context->state[2] = 0x3c6ef372;
    context->state[3] = 0xa54ff53a;
    context->state[4] = 0x510e527f;
    context->state[5] = 0x9b05688c;
    context->state[6] = 0x1f83d9ab;
    context->state[7] = 0x5be0cd19;
}

// Helper function to process the buffer
void sha256_transform(struct SHA256Context *context, const BYTE data[BLOCK_SIZE]) {
    WORD a, b, c, d, e, f, g, h, i, j, t1, t2, w[64];
    
    for (i = 0; i < 16; i++) {
        w[i] = (data[i * 4] << 24) | (data[i * 4 + 1] << 16) |
               (data[i * 4 + 2] << 8) | (data[i * 4 + 3]);
    }
    
    for (i = 16; i < 64; i++) {
        w[i] = w[i - 16] + (w[i - 7]) +
               ((w[i - 15] >> 7) | (w[i - 15] << (32 - 7))) +
               ((w[i - 15] >> 18) | (w[i - 15] << (32 - 18))) +
               (w[i - 15] >> 3);
    }

    a = context->state[0];
    b = context->state[1];
    c = context->state[2];
    d = context->state[3];
    e = context->state[4];
    f = context->state[5];
    g = context->state[6];
    h = context->state[7];
    
    for (i = 0; i < 64; i++) {
        t1 = h + ((e >> 6) | (e << (32 - 6))) + ((e & f) ^ (~e & g)) + k[i] + w[i];
        t2 = ((a >> 2) | (a << (32 - 2))) + ((a & b) ^ (a & c) ^ (b & c));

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

// Update input buffer
void sha256_update(struct SHA256Context *context, const BYTE *data, size_t len) {
    size_t i, idx, partLen;

    idx = (context->count[0] >> 3) & 0x3F;
    if ((context->count[0] += (len << 3)) < (len << 3)) {
        context->count[1]++;
    }
    context->count[1] += (len >> 29);

    partLen = BLOCK_SIZE - idx;

    if (len >= partLen) {
        memcpy(&context->buffer[idx], data, partLen);
        sha256_transform(context, context->buffer);
        for (i = partLen; i + BLOCK_SIZE <= len; i += BLOCK_SIZE) {
            sha256_transform(context, &data[i]);
        }
        idx = 0;
    } else {
        i = 0;
    }

    memcpy(&context->buffer[idx], &data[i], len - i);
}

// Finalize the hash and output the result
void sha256_final(struct SHA256Context *context, BYTE hash[HASH_SIZE]) {
    static const BYTE padding[BLOCK_SIZE] = { 0x80 };
    BYTE temp[BLOCK_SIZE];
    unsigned int bits[8];
    unsigned int i;

    bits[0] = (context->count[0] >> 24) & 0xFF;
    bits[1] = (context->count[0] >> 16) & 0xFF;
    bits[2] = (context->count[0] >> 8) & 0xFF;
    bits[3] = context->count[0] & 0xFF;
    bits[4] = (context->count[1] >> 24) & 0xFF;
    bits[5] = (context->count[1] >> 16) & 0xFF;
    bits[6] = (context->count[1] >> 8) & 0xFF;
    bits[7] = context->count[1] & 0xFF;

    size_t idx = (context->count[0] >> 3) & 0x3F;
    size_t padLen = (idx < 56) ? (56 - idx) : (120 - idx);
   
    sha256_update(context, padding, padLen);
    sha256_update(context, (BYTE*)bits, sizeof(bits));

    for (i = 0; i < 8; i++) {
        hash[i * 4] = (context->state[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (context->state[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (context->state[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = context->state[i] & 0xFF;
    }
}

// Main function to demonstrate hashing
int main() {
    struct SHA256Context ctx;
    BYTE hash[HASH_SIZE];
    const char *data = "Hello, this is a test string to hash using SHA-256!";
    
    sha256_init(&ctx);
    sha256_update(&ctx, (BYTE*)data, strlen(data));
    sha256_final(&ctx, hash);

    printf("SHA-256 Hash: ");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    
    return 0;
}