//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 10000

void init_array(int arr[N]) {
    for (int i = 0; i < N; i++) {
        arr[i] = i % 2 ? 1 : 0;
    }
}

void print_array(int arr[N]) {
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[N];
    init_array(arr);

    double start, end, elapsed;
    int i;

    for (i = 0; i < 10; i++) {
        start = clock();
        for (int j = 0; j < N; j++) {
            arr[j] = arr[j] + arr[j];
        }
        end = clock();
        elapsed = (end - start) / CLOCKS_PER_SEC;
        printf("Iteration %d took %f seconds\n", i, elapsed);
    }

    for (i = 0; i < 10; i++) {
        start = clock();
        for (int j = 0; j < N; j++) {
            arr[j] = arr[j] * arr[j];
        }
        end = clock();
        elapsed = (end - start) / CLOCKS_PER_SEC;
        printf("Iteration %d took %f seconds\n", i, elapsed);
    }

    for (i = 0; i < 10; i++) {
        start = clock();
        for (int j = 0; j < N; j++) {
            arr[j] = arr[j] / arr[j];
        }
        end = clock();
        elapsed = (end - start) / CLOCKS_PER_SEC;
        printf("Iteration %d took %f seconds\n", i, elapsed);
    }

    return 0;
}