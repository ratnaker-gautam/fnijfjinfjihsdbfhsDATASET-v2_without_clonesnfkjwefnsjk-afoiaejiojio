//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define MIN_FREQUENCY 5

typedef struct {
    unsigned char data[BLOCK_SIZE];
    unsigned char compressed[BLOCK_SIZE];
    unsigned char run_length[BLOCK_SIZE];
    unsigned char position;
    unsigned int frequency[256];
} CompressionBlock;

void initFrequencies(CompressionBlock *block) {
    memset(block->frequency, 0, sizeof(block->frequency));
}

void updateFrequencies(unsigned char value, CompressionBlock *block) {
    block->frequency[value]++;
}

void encodeRunLength(unsigned char value, CompressionBlock *block) {
    if (block->position == 0 || block->data[block->position - 1] != value) {
        block->run_length[block->position] = 1;
        block->compressed[block->position++] = value;
    } else {
        block->run_length[block->position - 1]++;
    }
}

void compressBlock(CompressionBlock *block) {
    unsigned char current = block->data[0];
    initFrequencies(block);

    for (int i = 0; i < BLOCK_SIZE - 1; i++) {
        updateFrequencies(block->data[i], block);
        encodeRunLength(block->data[i], block);
        current = block->data[i + 1];
    }

    updateFrequencies(current, block);
    encodeRunLength(current, block);
}

void decompressBlock(CompressionBlock *block) {
    unsigned char current = block->compressed[0];
    int index = 0;

    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (block->run_length[index] > 0) {
            block->data[i] = current;
            index++;
        } else {
            current = block->compressed[index++];
        }
    }

    for (int i = 0; i < MIN_FREQUENCY; i++) {
        updateFrequencies(block->data[i], block);
    }
}

int main() {
    CompressionBlock block;
    char input[BLOCK_SIZE];
    char output[BLOCK_SIZE * 2];

    fgets(input, BLOCK_SIZE, stdin);

    compressBlock(&block);

    int length = 0;

    for (int i = 0; i < BLOCK_SIZE; i++) {
        if (block.run_length[i] > 0) {
            output[length++] = block.compressed[i];
            if (block.run_length[i] > 1) {
                output[length++] = block.run_length[i] - 1;
            }
        } else {
            output[length++] = block.compressed[i];
        }
    }

    printf("Compressed data: ");
    for (int i = 0; i < length; i++) {
        putchar(output[i]);
    }
    printf("\n");

    decompressBlock(&block);

    printf("Decompressed data: ");
    for (int i = 0; i < BLOCK_SIZE; i++) {
        putchar(block.data[i]);
    }
    printf("\n");

    return 0;
}