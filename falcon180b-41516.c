//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000
#define MAX_ITERATIONS 10000
#define PI 3.14159265358979323846

double time_diff(struct timespec start, struct timespec end) {
    double diff_secs = (double)end.tv_sec - (double)start.tv_sec;
    double diff_nsecs = (double)end.tv_nsec - (double)start.tv_nsec;
    return diff_secs + diff_nsecs * 1e-9;
}

void mandelbrot_set(int max_iterations, double real, double imag, int *iterations) {
    double z_real = 0.0;
    double z_imag = 0.0;
    *iterations = 0;

    while (z_real * z_real + z_imag * z_imag <= 4.0 && *iterations < max_iterations) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        double temp_imag = 2.0 * z_real * z_imag + imag;
        z_real = temp_real;
        z_imag = temp_imag;
        (*iterations)++;
    }
}

int main() {
    int iterations;
    double start_time, end_time;
    struct timespec start, end;

    double real, imag;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        real = (double)rand() / RAND_MAX * 3.0 - 2.0;
        for (j = 0; j < SIZE; j++) {
            imag = (double)rand() / RAND_MAX * 2.0 - 1.0;
            mandelbrot_set(MAX_ITERATIONS, real, imag, &iterations);
        }
    }

    clock_gettime(CLOCK_REALTIME, &start);

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            real = (double)i / SIZE * 3.0 - 2.0;
            imag = (double)j / SIZE * 2.0 - 1.0;
            mandelbrot_set(MAX_ITERATIONS, real, imag, &iterations);
        }
    }

    clock_gettime(CLOCK_REALTIME, &end);

    start_time = time_diff(start, end);

    printf("Time taken: %lf seconds\n", start_time);

    return 0;
}