//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define WINDOW_SIZE 512
#define THRESHOLD 128

typedef struct {
    unsigned char data[BLOCK_SIZE];
    unsigned char compressed_data[BLOCK_SIZE];
    int index;
} block;

void rle_encode(unsigned char *data, int *len) {
    int i = 0, count = 1;
    while (i < *len - 1 && data[i] == data[i+1]) {
        count++;
        i++;
    }

    if (count > 1) {
        data[i] |= (count-1) << 5;
        *len += -i - 1;
        i -= (count-1);
    }
}

void compress_block(block *b) {
    int i, j, index = 0;

    for (i = 0; i < WINDOW_SIZE; i += THRESHOLD) {
        rle_encode(b->data + i, &index);
        memcpy(b->compressed_data + index, b->data + i, THRESHOLD);
    }

    for (i = WINDOW_SIZE, j = index; i < BLOCK_SIZE; i++) {
        if (!index || b->data[i] != b->data[i-1]) {
            b->compressed_data[j++] = b->data[i];
            rle_encode(b->data + i-WINDOW_SIZE, &index);
            memcpy(b->compressed_data + j, b->data + i-WINDOW_SIZE, THRESHOLD);
        }
    }

    b->index = index + j;
}

void compress_file(char *input_file, char *output_file) {
    FILE *in = fopen(input_file, "rb"), *out = fopen(output_file, "wb");
    block b;
    size_t read_bytes;

    while (fread(b.data, 1, BLOCK_SIZE, in) > 0) {
        compress_block(&b);
        fwrite(b.compressed_data, 1, b.index, out);
    }

    fclose(in);
    fclose(out);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    compress_file(argv[1], argv[2]);
    printf("File compressed successfully.\n");
    return 0;
}