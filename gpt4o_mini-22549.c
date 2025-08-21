//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint32_t hash[5];
} sha1_ctx;

#define LEFTROTATE(x, b) ((x << b) | (x >> (32 - b)))

void sha1_init(sha1_ctx *context) {
    context->hash[0] = 0x67452301;
    context->hash[1] = 0xEFCDAB89;
    context->hash[2] = 0x98BADCFE;
    context->hash[3] = 0x10325476;
    context->hash[4] = 0xC3D2E1F0;
}

void sha1_process(sha1_ctx *context, const uint8_t *data, size_t len) {
    uint32_t words[80] = {0};
    uint32_t a, b, c, d, e;
    size_t i;

    // Process each 512-bit chunk
    for (i = 0; i < len / 64; i++) {
        const uint8_t *chunk = data + i * 64;
        // Break chunk into sixteen 32-bit big-endian words
        for (int j = 0; j < 16; j++) {
            words[j] = (chunk[j * 4] << 24) | (chunk[j * 4 + 1] << 16) |
                       (chunk[j * 4 + 2] << 8) | (chunk[j * 4 + 3]);
        }

        // Extend the sixteen 32-bit words into eighty 32-bit words
        for (int j = 16; j < 80; j++) {
            words[j] = LEFTROTATE(words[j - 3] ^ words[j - 8] ^ words[j - 14] ^ words[j - 16], 1);
        }

        // Initialize hash value for this chunk
        a = context->hash[0];
        b = context->hash[1];
        c = context->hash[2];
        d = context->hash[3];
        e = context->hash[4];

        // Main loop
        for (int j = 0; j < 80; j++) {
            uint32_t f, k;
            if (j < 20) {
                f = (b & c) | (~b & d);
                k = 0x5A827999;
            } else if (j < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (j < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }

            uint32_t temp = LEFTROTATE(a, 5) + f + e + k + words[j];
            e = d;
            d = c;
            c = LEFTROTATE(b, 30);
            b = a;
            a = temp;
        }

        // Add the compressed chunk to the current hash value
        context->hash[0] += a;
        context->hash[1] += b;
        context->hash[2] += c;
        context->hash[3] += d;
        context->hash[4] += e;
    }
}

void sha1_final(sha1_ctx *context, uint8_t digest[20]) {
    for (int i = 0; i < 5; i++) {
        digest[i * 4]     = (context->hash[i] >> 24) & 0xFF;
        digest[i * 4 + 1] = (context->hash[i] >> 16) & 0xFF;
        digest[i * 4 + 2] = (context->hash[i] >> 8) & 0xFF;
        digest[i * 4 + 3] = context->hash[i] & 0xFF;
    }
}

void surrealist_hash(const char *input) {
    sha1_ctx context;
    uint8_t digest[20];

    sha1_init(&context);
    sha1_process(&context, (const uint8_t *)input, strlen(input));
    sha1_final(&context, digest);

    printf("In the kaleidoscope of hashes, the surreal bytes of the world whisper:\n");
    for (int i = 0; i < sizeof(digest); i++) {
        printf("%02x", digest[i]);
    }
    printf("\nEmbrace the ethereal output, as it dances through the digital void.\n");
}

int main() {
    char *phrase = "The coffee cups are full of stars, dancing under the surreal moonlight.";
    printf("Hashing the phrase: \"%s\"\n", phrase);
    surrealist_hash(phrase);
    return 0;
}