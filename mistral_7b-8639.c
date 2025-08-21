//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define TORTOISE_STRIDE 1
#define HARE_STRIDE 2

typedef unsigned int uint32_t;

void tortoise(uint32_t *arr) {
    uint32_t i = 0;
    for (; i < SIZE; i += TORTOISE_STRIDE)
        arr[i] *= 2;
}

void hare(uint32_t *arr) {
    uint32_t i = 0, jump = HARE_STRIDE;
    for (; i < SIZE; i += jump) {
        if (i + HARE_STRIDE < SIZE)
            arr[i] += arr[i + HARE_STRIDE];
        arr[i] *= 2;
        jump = (jump > HARE_STRIDE) ? jump - HARE_STRIDE : HARE_STRIDE;
    }
}

int main() {
    uint32_t *arr = calloc(SIZE, sizeof(uint32_t));
    clock_t start, end;
    double elapsed_time;

    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Fill the array with zeros for benchmarking
    for (uint32_t i = 0; i < SIZE; ++i)
        arr[i] = 0;

    start = clock();
    tortoise(arr);
    end = clock();

    printf("Tortoise took %f seconds\n",
           elapsed_time = (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    hare(arr);
    end = clock();

    printf("Hare took %f seconds\n", elapsed_time = (double)(end - start) / CLOCKS_PER_SEC);

    free(arr);
    return EXIT_SUCCESS;
}