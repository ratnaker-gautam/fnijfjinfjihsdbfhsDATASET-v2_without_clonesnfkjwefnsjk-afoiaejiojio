//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 10000

struct my_struct {
    int a;
    char b[10];
    float c;
};

int main() {
    struct my_struct arr[N];
    int i, j;
    clock_t start, end;

    // Initialize the array with random values
    for (i = 0; i < N; i++) {
        arr[i].a = rand() % 100;
        for (j = 0; j < 10; j++) {
            arr[i].b[j] = 'A' + (rand() % 26);
        }
        arr[i].c = (float)rand() / RAND_MAX;
    }

    // Measure the time it takes to access each element of the array
    start = clock();
    for (i = 0; i < N; i++) {
        for (j = 0; j < 10; j++) {
            arr[i].b[j];
        }
    }
    end = clock();
    printf("Access time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Measure the time it takes to iterate over the array
    start = clock();
    for (i = 0; i < N; i++) {
        for (j = 0; j < 10; j++) {
            arr[i].a;
        }
    }
    end = clock();
    printf("Iteration time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Measure the time it takes to calculate the sum of all elements
    start = clock();
    float sum = 0;
    for (i = 0; i < N; i++) {
        sum += arr[i].c;
    }
    end = clock();
    printf("Sum time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}