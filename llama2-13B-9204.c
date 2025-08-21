//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000
#define M 100

struct bench_data {
    int n;
    int m;
    double start;
    double end;
    double time;
};

void init_bench(struct bench_data *data) {
    data->n = N;
    data->m = M;
    data->start = clock();
}

void run_bench(struct bench_data *data) {
    int i;
    for (i = 0; i < data->n; i++) {
        double x = drand48() * 10.0 - 5.0;
        double y = drand48() * 10.0 - 5.0;
        double z = x * x + y * y;
        if (z < 0) {
            z = -z;
        }
        double result = sqrt(z);
        if (result == 0.0) {
            result = 1.0;
        }
        data->time += clock() - data->start;
    }
}

void print_bench(struct bench_data *data) {
    double time_per_op = data->time / data->n;
    printf("Benchmark Results\n");
    printf("------------------\n");
    printf("N = %d, M = %d\n", data->n, data->m);
    printf("Time per operation: %f\n", time_per_op);
}

int main() {
    struct bench_data data;
    init_bench(&data);
    for (int i = 0; i < M; i++) {
        run_bench(&data);
    }
    print_bench(&data);
    return 0;
}