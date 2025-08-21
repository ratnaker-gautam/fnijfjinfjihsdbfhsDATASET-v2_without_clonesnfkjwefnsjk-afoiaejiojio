//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 10000
#define M 100

struct stats {
    double mean;
    double var;
    double stddev;
};

void init_stats(struct stats *s) {
    s->mean = 0;
    s->var = 0;
    s->stddev = 0;
}

void add_data(struct stats *s, double x) {
    s->mean += x;
    s->var += (x - s->mean) * (x - s->mean);
    s->stddev += sqrt(s->var);
}

void print_stats(struct stats *s) {
    printf("Mean: %f\n", s->mean / N);
    printf("Variance: %f\n", s->var / N);
    printf("Standard Deviation: %f\n", s->stddev / sqrt(N));
}

int main() {
    struct stats stats;
    init_stats(&stats);

    for (int i = 0; i < N; i++) {
        double x = (double)rand() / RAND_MAX;
        add_data(&stats, x);
    }

    print_stats(&stats);

    for (int i = 0; i < M; i++) {
        double x = (double)rand() / RAND_MAX;
        add_data(&stats, x);
    }

    print_stats(&stats);

    return 0;
}