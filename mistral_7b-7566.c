//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 100000
#define M 100

void generate_array(int *a) {
    for (size_t i = 0; i < N; i++) {
        a[i] = rand() % M;
    }
}

void print_array(int *a) {
    for (size_t i = 0; i < N; i++) {
        printf("%d ", a[i]);
        if ((i + 1) % M == 0) {
            printf("\n");
        }
    }
}

void sum_elements(int *a, int *sum) {
    for (size_t i = 0; i < N; i++) {
        *sum += a[i];
    }
}

void find_max_element(int *a, int *max) {
    *max = a[0];
    for (size_t i = 1; i < N; i++) {
        if (a[i] > *max) {
            *max = a[i];
        }
    }
}

int main() {
    srand(time(NULL));

    int a[N];
    int sum = 0;
    int max = 0;

    generate_array(a);

    clock_t start = clock();
    sum_elements(a, &sum);
    clock_t end = clock();

    printf("Sum of elements: %d\n", sum);
    printf("Time taken to calculate sum: %.16f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    generate_array(a);

    clock_t start2 = clock();
    find_max_element(a, &max);
    clock_t end2 = clock();

    printf("Maximum element: %d\n", max);
    printf("Time taken to find maximum element: %.16f seconds\n", (float)(end2 - start2) / CLOCKS_PER_SEC);

    print_array(a);

    return 0;
}