//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10000

struct complex {
    float real;
    float imag;
};

void bench_complex_ops(struct complex *arr) {
    for (int i = 0; i < N; i++) {
        arr[i].real += arr[i].real;
        arr[i].imag += arr[i].imag;
        arr[i].real *= arr[i].real;
        arr[i].imag *= arr[i].imag;
        arr[i].real /= arr[i].real;
        arr[i].imag /= arr[i].imag;
    }
}

void bench_array_ops(float *arr) {
    for (int i = 0; i < N; i++) {
        arr[i] += arr[i];
        arr[i] *= arr[i];
    }
}

void bench_math_ops(float *arr) {
    for (int i = 0; i < N; i++) {
        arr[i] += sin(arr[i]);
        arr[i] += cos(arr[i]);
    }
}

int main() {
    struct complex arr[N];
    float arr_float[N];
    clock_t start, end;

    for (int i = 0; i < N; i++) {
        arr[i].real = i / 10.0f;
        arr[i].imag = i / 10.0f;
        arr_float[i] = i / 10.0f;
    }

    start = clock();
    bench_complex_ops(arr);
    end = clock();
    printf("Complex ops took %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    bench_array_ops(arr_float);
    end = clock();
    printf("Array ops took %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    bench_math_ops(arr_float);
    end = clock();
    printf("Math ops took %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}