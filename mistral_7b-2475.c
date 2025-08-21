//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define BITS_PER_GROUP 3
#define LOOKUP_TABLE_SIZE (1 << (BITS_PER_GROUP * 3))

typedef struct {
    unsigned char data[LOOKUP_TABLE_SIZE];
    unsigned int table[LOOKUP_TABLE_SIZE];
} Compressor;

static void init_lookup_table(Compressor* compressor) {
    unsigned int i, j, bit_group;
    for (i = 0; i < LOOKUP_TABLE_SIZE; ++i) {
        bit_group = i >> (BITS_PER_GROUP * 2);
        compressor->table[i] = bit_group | ((i & ((1 << BITS_PER_GROUP) - 1)) << 1) | ((i >> BITS_PER_GROUP) << BITS_PER_GROUP);
        compressor->data[i] = (unsigned char) i;
    }
}

static void compress(const unsigned char* input, unsigned char* output, size_t length, Compressor* compressor) {
    size_t i, j;
    unsigned int bit_group;

    for (i = 0; i < length; i += BITS_PER_GROUP) {
        bit_group = (input[i] << BITS_PER_GROUP) | (input[i + 1] & ~((1 << BITS_PER_GROUP) - 1)) | (input[i + 2] >> BITS_PER_GROUP);
        *output++ = compressor->table[bit_group];
    }
}

static void decompress(const unsigned char* input, unsigned char* output, size_t length, const Compressor* compressor) {
    size_t i;

    for (i = 0; i < length; ++i) {
        *output++ = compressor->data[input[i]];
    }
}

int main() {
    const unsigned char input[] = {0x01, 0x11, 0x10, 0x11, 0x01, 0x01, 0x10, 0x01, 0x11, 0x11};
    Compressor compressor;
    unsigned char output[sizeof(input)];
    size_t i;

    init_lookup_table(&compressor);
    compress(&input[0], output, sizeof(input), &compressor);

    for (i = 0; i < sizeof(output); ++i) {
        putchar(output[i]);
    }
    putchar('\n');

    unsigned char input2[sizeof(output)];
    decompress(output, input2, sizeof(output), &compressor);

    for (i = 0; i < sizeof(input2); ++i) {
        putchar(isprint(input2[i]) ? input2[i] : '.');
    }
    putchar('\n');

    return 0;
}