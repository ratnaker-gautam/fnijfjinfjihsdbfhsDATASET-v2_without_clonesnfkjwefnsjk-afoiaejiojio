//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>

#define N 1000000
#define M 1000

int a[N];
int b[N];
int c[N];

void init() {
    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }
}

void sum(int *a, int *b, int *c) {
    for (int i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }
}

void multiply(int *a, int *b, int *c) {
    for (int i = 0; i < N; i++) {
        c[i] = a[i] * b[i];
    }
}

void square(int *a, int *b) {
    for (int i = 0; i < N; i++) {
        a[i] = b[i] * b[i];
    }
}

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000;
}

int main() {
    init();

    double start_time = get_time();
    sum(a, b, c);
    double end_time = get_time();
    double sum_time = end_time - start_time;

    start_time = get_time();
    multiply(a, b, c);
    end_time = get_time();
    double multiply_time = end_time - start_time;

    start_time = get_time();
    square(a, a);
    end_time = get_time();
    double square_time = end_time - start_time;

    printf("Sum time: %lf\n", sum_time);
    printf("Multiply time: %lf\n", multiply_time);
    printf("Square time: %lf\n", square_time);

    return 0;
}