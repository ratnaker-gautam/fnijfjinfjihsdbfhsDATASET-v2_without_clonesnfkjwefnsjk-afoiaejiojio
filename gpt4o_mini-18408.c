//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BLOCK_SIZE 64
#define HASH_SIZE 20

typedef struct {
    uint32_t h[5];
    uint32_t total_length[2];
    uint8_t buffer[BLOCK_SIZE];
    size_t buffer_length;
} SHA1Context;

void initialize_context(SHA1Context* context) {
    context->h[0] = 0x67452301;
    context->h[1] = 0xEFCDAB89;
    context->h[2] = 0x98BADCFE;
    context->h[3] = 0x10325476;
    context->h[4] = 0xC3D2E1F0;
    context->total_length[0] = 0;
    context->total_length[1] = 0;
    context->buffer_length = 0;
}

void process_block(SHA1Context* context) {
    uint32_t W[80];
    for (int i = 0; i < 16; ++i) {
        W[i] = (context->buffer[i * 4] << 24) | (context->buffer[i * 4 + 1] << 16) |
               (context->buffer[i * 4 + 2] << 8) | (context->buffer[i * 4 + 3]);
    }
    for (int i = 16; i < 80; ++i) {
        W[i] = (W[i - 3] ^ W[i - 8] ^ W[i - 14] ^ W[i - 16]);
        W[i] = (W[i] << 1) | (W[i] >> 31);
    }

    uint32_t a = context->h[0];
    uint32_t b = context->h[1];
    uint32_t c = context->h[2];
    uint32_t d = context->h[3];
    uint32_t e = context->h[4];

    for (int i = 0; i < 80; ++i) {
        uint32_t f, k;
        if (i < 20) {
            f = (b & c) | ((~b) & d);
            k = 0x5A827999;
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = 0x6ED9EBA1;
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = 0x8F1BBCDC;
        } else {
            f = b ^ c ^ d;
            k = 0xCA62C1D6;
        }
        uint32_t temp = (a << 5) | (a >> 27);
        a = (temp + f + e + k + W[i]) & 0xFFFFFFFF;
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
    }

    context->h[0] = (context->h[0] + a) & 0xFFFFFFFF;
    context->h[1] = (context->h[1] + b) & 0xFFFFFFFF;
    context->h[2] = (context->h[2] + c) & 0xFFFFFFFF;
    context->h[3] = (context->h[3] + d) & 0xFFFFFFFF;
    context->h[4] = (context->h[4] + e) & 0xFFFFFFFF;
}

void pad_buffer(SHA1Context* context) {
    context->buffer[context->buffer_length++] = 0x80;

    if (context->buffer_length > 56) {
        while (context->buffer_length < BLOCK_SIZE) {
            context->buffer[context->buffer_length++] = 0x00;
        }
        process_block(context);
        context->buffer_length = 0;
    }

    while (context->buffer_length < 56) {
        context->buffer[context->buffer_length++] = 0x00;
    }

    context->total_length[0] += context->buffer_length * 8;
    context->buffer[56] = (context->total_length[0] >> 24) & 0xFF;
    context->buffer[57] = (context->total_length[0] >> 16) & 0xFF;
    context->buffer[58] = (context->total_length[0] >> 8) & 0xFF;
    context->buffer[59] = (context->total_length[0]) & 0xFF;

    context->buffer[60] = (context->total_length[1] >> 24) & 0xFF;
    context->buffer[61] = (context->total_length[1] >> 16) & 0xFF;
    context->buffer[62] = (context->total_length[1] >> 8) & 0xFF;
    context->buffer[63] = (context->total_length[1]) & 0xFF;

    process_block(context);
}

void update(SHA1Context* context, const uint8_t* data, size_t len) {
    context->total_length[0] += (len * 8);

    size_t i = 0;
    while (i < len) {
        size_t to_copy = BLOCK_SIZE - context->buffer_length;
        if (to_copy > len - i) {
            to_copy = len - i;
        }

        memcpy(context->buffer + context->buffer_length, data + i, to_copy);
        context->buffer_length += to_copy;
        i += to_copy;

        if (context->buffer_length == BLOCK_SIZE) {
            process_block(context);
            context->buffer_length = 0;
        }
    }
}

void final(SHA1Context* context, uint8_t hash[HASH_SIZE]) {
    pad_buffer(context);

    for (int i = 0; i < 5; ++i) {
        hash[i * 4 + 0] = (context->h[i] >> 24) & 0xFF;
        hash[i * 4 + 1] = (context->h[i] >> 16) & 0xFF;
        hash[i * 4 + 2] = (context->h[i] >> 8) & 0xFF;
        hash[i * 4 + 3] = (context->h[i]) & 0xFF;
    }
}

void compute_sha1(const uint8_t* data, size_t len, uint8_t hash[HASH_SIZE]) {
    SHA1Context context;
    initialize_context(&context);
    update(&context, data, len);
    final(&context, hash);
}

void print_hash(const uint8_t hash[HASH_SIZE]) {
    for (int i = 0; i < HASH_SIZE; ++i) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    const char* message = "Hello, this is an example of SHA1 implementation!";
    size_t len = strlen(message);
    uint8_t hash[HASH_SIZE];

    compute_sha1((const uint8_t*)message, len, hash);
    printf("SHA1 Digest: ");
    print_hash(hash);

    return 0;
}