//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <unistd.h>

#define N 1000000
#define M 256

typedef struct {
    uint8_t data[M];
} Block;

void fill_block(Block *b, int seed) {
    srand(seed);
    for (int i = 0; i < M; i++) {
        b->data[i] = rand() % 256;
    }
}

void transform_block(Block *b) {
    for (int i = 0; i < M; i++) {
        b->data[i] = (b->data[i] ^ 0xAA) + 7;
    }
}

void perform_critical_op(Block *blocks) {
    for (int i = 0; i < N; i++) {
        transform_block(&blocks[i]);
    }
}

void write_output(Block *blocks, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("File open error");
        return;
    }
    fwrite(blocks, sizeof(Block), N, fp);
    fclose(fp);
}

void read_input(Block *blocks, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("File open error");
        return;
    }
    fread(blocks, sizeof(Block), N, fp);
    fclose(fp);
}

double timed_operation(void (*op)(Block*), Block *blocks) {
    clock_t start = clock();
    op(blocks);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

void critical_function(Block *blocks) {
    perform_critical_op(blocks);
}

void random_fill_and_write(const char *filename) {
    Block *blocks = malloc(N * sizeof(Block));
    if (!blocks) {
        perror("Memory allocation error");
        return;
    }
    
    for (int i = 0; i < N; i++) {
        fill_block(&blocks[i], i);
    }

    write_output(blocks, filename);
    free(blocks);
}

void process_file(const char *input_file, const char *output_file) {
    Block *blocks = malloc(N * sizeof(Block));
    if (!blocks) {
        perror("Memory allocation error");
        return;
    }

    read_input(blocks, input_file);
    double time_taken = timed_operation(critical_function, blocks);
    printf("Processing completed in: %f seconds\n", time_taken);
    write_output(blocks, output_file);
    free(blocks);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1], argv[2]);

    random_fill_and_write("random_data.bin");

    return EXIT_SUCCESS;
}