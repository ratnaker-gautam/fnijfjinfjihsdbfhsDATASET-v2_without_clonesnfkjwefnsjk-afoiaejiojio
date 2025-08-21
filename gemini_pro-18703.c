//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define MEM_BLOCK_SIZE 1024
#define MEM_BLOCK_COUNT 1000
#define MEM_SIZE (MEM_BLOCK_SIZE * MEM_BLOCK_COUNT)

// Entropy of a memory block
double entropy(uint8_t *block, size_t size) {
    double h = 0;
    double p;
    uint8_t c;
    for (size_t i = 0; i < size; i++) {
        c = block[i];
        p = (double)c / 256;
        if (p > 0) {
            h += -p * log2(p);
        }
    }
    return h;
}

// Shannon's H function (cumulative entropy)
double cumulative_entropy(uint8_t *mem, size_t size) {
    double h = 0;
    uint8_t *block;
    for (size_t i = 0; i < size; i += MEM_BLOCK_SIZE) {
        block = mem + i;
        h += entropy(block, MEM_BLOCK_SIZE);
    }
    return h;
}

// Print a histogram of entropy values
void print_histogram(double *hist, size_t size) {
    double max = 0;
    for (size_t i = 0; i < size; i++) {
        if (hist[i] > max) {
            max = hist[i];
        }
    }
    for (size_t i = 0; i < size; i++) {
        printf("%2.2f: ", hist[i]);
        for (size_t j = 0; j < (hist[i] / max) * 50; j++) {
            printf("#");
        }
        printf("\n");
    }
}

int main() {
    // Allocate memory
    uint8_t *mem = malloc(MEM_SIZE);
    if (mem == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Initialize memory with random data
    srand(time(NULL));
    for (size_t i = 0; i < MEM_SIZE; i++) {
        mem[i] = rand() % 256;
    }

    // Calculate cumulative entropy
    double h = cumulative_entropy(mem, MEM_SIZE);

    // Print entropy histogram
    double hist[11];
    for (size_t i = 0; i < 11; i++) {
        hist[i] = 0;
    }
    for (size_t i = 0; i < MEM_SIZE; i += MEM_BLOCK_SIZE) {
        double e = entropy(mem + i, MEM_BLOCK_SIZE);
        hist[(int)(e * 10)]++;
    }
    printf("Entropy histogram:\n");
    print_histogram(hist, 11);

    // Print overall entropy
    printf("Overall entropy: %2.2f\n", h);

    // Free memory
    free(mem);

    return EXIT_SUCCESS;
}