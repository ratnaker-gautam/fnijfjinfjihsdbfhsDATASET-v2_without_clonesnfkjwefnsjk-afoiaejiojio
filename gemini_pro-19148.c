//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t word_t;

#define BITS_PER_BYTE_32 8
#define BYTES_PER_WORD_32 (32 / BITS_PER_BYTE_32)

#define BITS_PER_BYTE_64 8
#define BYTES_PER_WORD_64 (64 / BITS_PER_BYTE_64)

#define WORD_SIZE_32 (BYTES_PER_WORD_32 * sizeof(word_t))
#define WORD_SIZE_64 (BYTES_PER_WORD_64 * sizeof(word_t))

#define WORD_SIZE 64
#define WORD_SIZE_BYTES WORD_SIZE / BITS_PER_BYTE_64

uint8_t random_bits[WORD_SIZE_BYTES];

void oracle32(uint32_t *out, uint32_t *seed)
{
    out[0] ^= seed[0];
    out[0] >>= 1;
    out[0] ^= seed[0];
    out[0] ^= seed[0];
    out[0] = ((out[0] << 31) | (out[0] >> 1));
    out[0] ^ seed[0];
    out[0] = ((out[0] << 29) | (out[0] >> 3));
    out[0] ^= seed[0];
    out[0] = ((out[0] << 27) | (out[0] >> 5));
    out[0] ^= seed[0];
    out[0] = ((out[0] << 25) | (out[0] >> 7));
}

void oracle64(uint64_t *out, uint64_t *seed)
{
    out[0] ^= seed[0];
    out[0] >>= 1;
    out[0] ^= seed[0];
    out[0] ^= seed[0];
    out[0] = ((out[0] << 63) | (out[0] >> 1));
    out[0] ^= seed[0];
    out[0] = ((out[0] << 61) | (out[0] >> 3));
    out[0] ^= seed[0];
    out[0] = ((out[0] << 59) | (out[0] >> 5));
    out[0] ^= seed[0];
    out[0] = ((out[0] << 57) | (out[0] >> 7));
}

void oracle_init(void)
{
    for (uint32_t i = 0; i < WORD_SIZE_BYTES; i++)
        random_bits[i] = rand();
}

void oracle(void *out, void *seed)
{
    switch (WORD_SIZE)
    {
    case 32:
        oracle32(out, seed);
        break;
    case 64:
        oracle64(out, seed);
        break;
    }
}

int main(int argc, char **argv)
{
    oracle_init();
    uint64_t seed = 0xDEADBEEF;
    uint64_t output = 0xDEADBEEF;
    for (uint64_t i = 0; i < WORD_SIZE; i++)
    {
        oracle(&output, &seed);
        uint64_t bit = (output >> i) & 1;
        if (bit)
            printf("1");
        else
            printf("0");
    }
    printf("\n");
    return 0;
}