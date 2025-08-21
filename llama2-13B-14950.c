//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MILLISECONDS 1000
#define REPEATS 10000

void benchmark(const char *name, int size, int op) {
    int i, j, k;
    char buffer[MAX_LENGTH];
    clock_t start, end;

    srand(time(NULL));

    for (i = 0; i < REPEATS; i++) {
        for (j = 0; j < size; j++) {
            for (k = 0; k < size; k++) {
                if (op == 1) {
                    buffer[j * size + k] = (char)rand() % 26 + 'a';
                } else {
                    buffer[j * size + k] = 'z';
                }
            }
        }
        if (i % 100 == 0) {
            printf("%d iterations completed\n", i);
        }
    }

    start = clock();
    for (j = 0; j < size; j++) {
        for (k = 0; k < size; k++) {
            if (op == 1) {
                buffer[j * size + k] = (char)rand() % 26 + 'a';
            } else {
                buffer[j * size + k] = 'z';
            }
        }
    }
    end = clock();

    printf("%s took %f milliseconds (%f MHz)\n", name, (double)(end - start) / CLOCKS_PER_SEC * 1000,
           (double)size * (double)size * 1000 / (end - start) * MILLISECONDS);
}

int main() {
    int size = 1024;
    int op = 1;

    benchmark("Insertion", size, op);
    benchmark("Deletion", size, op);
    benchmark("Replacement", size, op);

    return 0;
}