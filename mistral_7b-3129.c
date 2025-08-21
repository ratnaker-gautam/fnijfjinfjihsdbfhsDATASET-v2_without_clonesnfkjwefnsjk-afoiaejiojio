//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compress(const unsigned char* input, unsigned char* output, size_t length) {
    size_t index = 0;
    size_t bit_count = 0;

    for (size_t i = 0; i < length; ++i) {
        output[index++] |= input[i] << bit_count;
        bit_count += 8;
        if (bit_count >= 8) {
            --index;
            putchar(index > 0 ? output[index] : 0);
            fwrite(&output[index], 1, sizeof(unsigned char), stdout);
            bit_count -= 8;
        }
    }

    if (bit_count >= 8) {
        putchar(input[length] >> (8 - bit_count));
        fwrite(&input[length], 1, sizeof(unsigned char), stdout);
    }
}

void decompress(const unsigned char* input, unsigned char* output, size_t length) {
    size_t index = 0;
    size_t bit_count = 0;

    for (size_t i = 0; i < length; ++i) {
        if (input[index] != 0) {
            bit_count = 8;
            while (bit_count > 0) {
                output[i] |= (input[index] & 1) << (7 - bit_count++);
                if (--bit_count == 0) {
                    ++i;
                    index = i;
                    break;
                }
            }
        } else {
            index++;
            if (index < length) {
                bit_count = (unsigned char)input[index];
                index++;
                while (bit_count > 0) {
                    output[i] |= (input[index] & 1) << (7 - bit_count--);
                    if (--bit_count == 0) {
                        index++;
                        break;
                    }
                }
            }
        }
    }
}

int main() {
    const unsigned char input[] = {
        0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
        0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x41,
        0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
        0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x41, 0x42,
        0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
        0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x41, 0x42, 0x43,
        0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b,
        0x4c
    };

    unsigned char output[sizeof(input)];

    compress(input, output, sizeof(input));
    printf("Compressed data: ");
    for (size_t i = 0; i < sizeof(output); ++i) {
        putchar(output[i]);
    }
    putchar('\n');

    size_t decompressed_length = sizeof(output);
    decompress(output, output, sizeof(output));

    printf("Decompressed data: ");
    for (size_t i = 0; i < decompressed_length; ++i) {
        putchar(output[i]);
    }
    putchar('\n');

    return 0;
}