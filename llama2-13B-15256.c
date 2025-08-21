//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10000
#define M 1000

struct bench_data {
    int n;
    int m;
    double start;
    double end;
    double duration;
};

void init_bench_data(struct bench_data *data) {
    data->n = N;
    data->m = M;
    data->start = clock();
}

void run_bench(struct bench_data *data) {
    int i;
    for (i = 0; i < data->n; i++) {
        double x = (double)i / data->m;
        x *= x;
    }
}

void print_bench_result(struct bench_data *data) {
    double duration = clock() - data->start;
    double avg_time = duration / data->n;
    printf("Benchmark Result:\n");
    printf("  N = %d, M = %d\n", data->n, data->m);
    printf("  Duration = %f seconds\n", duration);
    printf("  Avg Time = %f seconds per operation\n", avg_time);
}

int main() {
    struct bench_data data;
    init_bench_data(&data);

    for (int i = 0; i < 10; i++) {
        run_bench(&data);
        print_bench_result(&data);
    }

    return 0;
}