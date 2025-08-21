//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE 256
#define INPUT_BUFFER_SIZE 4096
#define OUTPUT_BUFFER_SIZE 4096

typedef struct {
    unsigned char input[INPUT_BUFFER_SIZE];
    unsigned char output[OUTPUT_BUFFER_SIZE];
    int pos_input, pos_output;
    unsigned short code[MAX_CODE];
} Compressor;

void initCodeTable(Compressor *compressor) {
    int i;
    for (i = 0; i < MAX_CODE; i++) {
        compressor->code[i] = i;
    }
    compressor->code['\0'] = 0;
}

unsigned short getNextCode(Compressor *compressor, const unsigned char *input, int length) {
    int i;
    unsigned short code;

    for (i = 0; i < length; i++) {
        code = compressor->code[input[i]];
        if (code >= MAX_CODE) {
            code = ++code & (MAX_CODE - 1);
            compressor->code[input[i]] = code << 3;
            for (int bit = 0; bit < 3; bit++) {
                unsigned char temp = compressor->output[compressor->pos_output--];
                compressor->output[compressor->pos_output] = code >> (8 - bit - 1);
                code = compressor->code[temp];
            }
        }
        compressor->pos_output++;
        compressor->code[input[i]] = code + 1;
    }

    return code;
}

int compress(const char *input, size_t *outputSize, char *compressed) {
    Compressor compressor;
    int pos_input = 0;
    int pos_output = 0;

    initCodeTable(&compressor);

    while (pos_input < strlen(input)) {
        compressor.input[pos_input] = (unsigned char)input[pos_input];
        unsigned short code = getNextCode(&compressor, compressor.input, pos_input > 0 ? 2 : 1);
        compressor.output[pos_output++] = (unsigned char)(code >> 5);
        compressor.output[pos_output++] = (unsigned char)(code >> 3);
        compressor.output[pos_output++] = (unsigned char)(code >> 1);
        compressor.output[pos_output++] = (unsigned char)code;
        pos_input++;
    }

    compressor.output[pos_output] = '\0';

    *outputSize = pos_output;
    memcpy(compressed, compressor.output, *outputSize);

    return 1;
}

int main() {
    const char *input = "The quick brown fox jumps over the lazy dog.";
    size_t outputSize;
    char compressed[OUTPUT_BUFFER_SIZE];

    int ret = compress(input, &outputSize, compressed);

    if (ret) {
        printf("Compressed data size: %zu\n", outputSize);
        printf("Compressed data:\n");
        fwrite(compressed, outputSize, 1, stdout);
    }

    return 0;
}