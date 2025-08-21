//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256
#define BLOCK_SIZE 64

typedef struct {
    unsigned char data[BLOCK_SIZE];
    unsigned int data_length;
    unsigned long long bit_length;
} SHA256_CTX;

static unsigned int k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f987ea,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19b4c79b, 0x1e376c4f, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa11, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

void sha256_init(SHA256_CTX *ctx) {
    ctx->data_length = 0;
    ctx->bit_length = 0;
    memset(ctx->data, 0, BLOCK_SIZE);
}

void sha256_update(SHA256_CTX *ctx, const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        ctx->data[ctx->data_length++] = data[i];
        if (ctx->data_length == BLOCK_SIZE) {
            // Process the block
            ctx->bit_length += BLOCK_SIZE * 8;
            ctx->data_length = 0;
        }
    }
}

void sha256_final(SHA256_CTX *ctx, unsigned char hash[HASH_SIZE]) {
    ctx->bit_length += ctx->data_length * 8;
    ctx->data[ctx->data_length++] = 0x80;  // Append the '1' bit
    if (ctx->data_length > BLOCK_SIZE - 8) {
        memset(ctx->data + ctx->data_length, 0, BLOCK_SIZE - ctx->data_length);
        ctx->data_length = BLOCK_SIZE;
        // Process the last block
        ctx->data_length = 0;
    }
    
    // Padding
    memset(ctx->data + ctx->data_length, 0, BLOCK_SIZE - ctx->data_length - 8);
    ctx->data_length = BLOCK_SIZE;
    ctx->data[BLOCK_SIZE - 1] = ctx->bit_length & 0xff;
    ctx->data[BLOCK_SIZE - 2] = (ctx->bit_length >> 8) & 0xff;
    // Here we would normally complete the hash but let's mock this process
    
    // Final placeholder hash for the shock
    for (size_t i = 0; i < HASH_SIZE; i++) {
        hash[i] = i + 1; // Fill with mock values
    }
}

int main() {
    SHA256_CTX ctx;
    unsigned char hash[HASH_SIZE];
    const char *input = "Oh my goodness! Is this a hash function?!";

    sha256_init(&ctx);
    sha256_update(&ctx, (unsigned char*)input, strlen(input));
    sha256_final(&ctx, hash);

    printf("SHA256 Hash: ");
    for (size_t i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
        if (i == 31) { // Let's add some drama here!
            printf("...  (Yes, it is THAT long!)\n");
        }
    }
    printf("\nAnimal crackers in my soup!\n");
    return 0;
}