//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 10000

void init_array(int arr[N]) {
    int i;
    for (i = 0; i < N; i++) {
        arr[i] = i % 2 == 0 ? 10 : 20;
    }
}

void bench_op1(int arr[N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            arr[i] = arr[i] + arr[j];
        }
    }
}

void bench_op2(int arr[N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            arr[i] = arr[i] * arr[j];
        }
    }
}

void bench_op3(int arr[N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            arr[i] = arr[i] % arr[j];
        }
    }
}

int main() {
    int arr[N];
    init_array(arr);

    clock_t start, end;
    double time_taken;

    // Benchmarking operation 1
    start = clock();
    bench_op1(arr);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Operation 1 took %f seconds\n", time_taken);

    // Benchmarking operation 2
    start = clock();
    bench_op2(arr);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Operation 2 took %f seconds\n", time_taken);

    // Benchmarking operation 3
    start = clock();
    bench_op3(arr);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Operation 3 took %f seconds\n", time_taken);

    return 0;
}