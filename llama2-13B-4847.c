//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define M 100

struct Complex {
    double real;
    double imag;
};

void bench_add(struct Complex *arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            arr[i].real += arr[j].real;
            arr[i].imag += arr[j].imag;
        }
    }
}

void bench_multiply(struct Complex *arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            arr[i].real *= arr[j].real;
            arr[i].imag *= arr[j].imag;
        }
    }
}

void bench_pow(struct Complex *arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            arr[i].real += pow(arr[j].real, arr[i].real);
            arr[i].imag += pow(arr[j].imag, arr[i].imag);
        }
    }
}

int main() {
    struct Complex arr[N];
    for (int i = 0; i < N; i++) {
        arr[i].real = drand48() * 10.0;
        arr[i].imag = drand48() * 10.0;
    }

    int iter = 10000;
    clock_t start, end;

    start = clock();
    for (int i = 0; i < iter; i++) {
        bench_add(arr, N);
    }
    end = clock();
    double add_time = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < iter; i++) {
        bench_multiply(arr, N);
    }
    end = clock();
    double multiply_time = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    for (int i = 0; i < iter; i++) {
        bench_pow(arr, N);
    }
    end = clock();
    double pow_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Addition: %f seconds\n", add_time);
    printf("Multiplication: %f seconds\n", multiply_time);
    printf("Powersion: %f seconds\n", pow_time);

    return 0;
}