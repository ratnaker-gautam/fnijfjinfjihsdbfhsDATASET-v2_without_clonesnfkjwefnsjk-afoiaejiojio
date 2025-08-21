//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <complex.h>

#define N 10000
#define M 1000
#define K 10

// Complex number struct
struct cnum {
    double real;
    double imag;
};

// Function to generate random complex numbers
struct cnum* cnum_rand(void) {
    struct cnum* c = malloc(sizeof(struct cnum));
    c->real = drand48() * 2 - 1;
    c->imag = drand48() * 2 - 1;
    return c;
}

// Function to add two complex numbers
struct cnum* cnum_add(struct cnum* a, struct cnum* b) {
    struct cnum* res = malloc(sizeof(struct cnum));
    res->real = a->real + b->real;
    res->imag = a->imag + b->imag;
    return res;
}

// Function to multiply two complex numbers
struct cnum* cnum_mul(struct cnum* a, struct cnum* b) {
    struct cnum* res = malloc(sizeof(struct cnum));
    res->real = a->real * b->real - a->imag * b->imag;
    res->imag = a->real * b->imag + a->imag * b->real;
    return res;
}

// Function to calculate the absolute value of a complex number
struct cnum* cnum_abs(struct cnum* a) {
    struct cnum* res = malloc(sizeof(struct cnum));
    res->real = fabs(a->real);
    res->imag = fabs(a->imag);
    return res;
}

// Function to calculate the squared magnitude of a complex number
struct cnum* cnum_mag(struct cnum* a) {
    struct cnum* res = malloc(sizeof(struct cnum));
    res->real = a->real * a->real + a->imag * a->imag;
    return res;
}

// Function to calculate the argument of a complex number
struct cnum* cnum_arg(struct cnum* a) {
    struct cnum* res = malloc(sizeof(struct cnum));
    res->real = atan2(a->imag, a->real);
    return res;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create an array of complex numbers
    struct cnum** arr = malloc(N * sizeof(struct cnum*));
    for (int i = 0; i < N; i++) {
        arr[i] = cnum_rand();
    }

    // Benchmark functions
    struct cnum* res_add, *res_mul, *res_abs, *res_mag, *res_arg;
    double t_add, t_mul, t_abs, t_mag, t_arg;

    // Warm up
    for (int i = 0; i < M; i++) {
        res_add = cnum_add(arr[i], arr[i]);
        res_mul = cnum_mul(arr[i], arr[i]);
        res_abs = cnum_abs(arr[i]);
        res_mag = cnum_mag(arr[i]);
        res_arg = cnum_arg(arr[i]);

        t_add = clock() - clock();
        t_mul = clock() - clock();
        t_abs = clock() - clock();
        t_mag = clock() - clock();
        t_arg = clock() - clock();

        printf("Warm up done. Add: %f, Mul: %f, Abs: %f, Mag: %f, Arg: %f\n",
               t_add / CLOCKS_PER_SEC,
               t_mul / CLOCKS_PER_SEC,
               t_abs / CLOCKS_PER_SEC,
               t_mag / CLOCKS_PER_SEC,
               t_arg / CLOCKS_PER_SEC);
    }

    // Benchmark loop
    for (int i = 0; i < K; i++) {
        res_add = cnum_add(arr[i], arr[i]);
        res_mul = cnum_mul(arr[i], arr[i]);
        res_abs = cnum_abs(arr[i]);
        res_mag = cnum_mag(arr[i]);
        res_arg = cnum_arg(arr[i]);

        t_add = clock() - clock();
        t_mul = clock() - clock();
        t_abs = clock() - clock();
        t_mag = clock() - clock();
        t_arg = clock() - clock();

        printf("Iteration %d: Add: %f, Mul: %f, Abs: %f, Mag: %f, Arg: %f\n",
               i,
               t_add / CLOCKS_PER_SEC,
               t_mul / CLOCKS_PER_SEC,
               t_abs / CLOCKS_PER_SEC,
               t_mag / CLOCKS_PER_SEC,
               t_arg / CLOCKS_PER_SEC);
    }

    return 0;
}