//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    uint64_t a;
    uint64_t b;
} multiplication_input;

typedef struct {
    uint64_t result;
} multiplication_output;

void my_multiplication(multiplication_input input, multiplication_output *output) {
    uint64_t a = input.a;
    uint64_t b = input.b;

    output->result = 0;

    for (size_t i = 0; i < 64; ++i) {
        if (b & 1ULL)
            output->result ^= a << i;
        a <<= 1;
        b >>= 1;
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <num1> <num2> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    uint64_t num1 = strtoull(argv[1], NULL, 10);
    uint64_t num2 = strtoull(argv[2], NULL, 10);

    multiplication_input input = {.a = num1, .b = num2};
    multiplication_output output;

    my_multiplication(input, &output);

    FILE *fp = fopen(argv[3], "wb");
    if (fp == NULL) {
        perror("Failed to open output file");
        exit(EXIT_FAILURE);
    }

    fwrite(&output.result, sizeof(output.result), 1, fp);
    fclose(fp);

    printf("Multiplication of %llu and %llu is: %llu\n", num1, num2, output.result);

    return EXIT_SUCCESS;
}