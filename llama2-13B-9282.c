//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 10
#define P 100

struct sample {
    int x;
    int y;
};

void init_samples(struct sample *samples, int n) {
    int i;
    for (i = 0; i < n; i++) {
        samples[i].x = rand() % M;
        samples[i].y = rand() % M;
    }
}

void generate_data(struct sample *samples, int n) {
    int i;
    for (i = 0; i < n; i++) {
        samples[i].x += samples[i].y * 2;
    }
}

void compute_stats(struct sample *samples, int n) {
    int i;
    int sum_x = 0;
    int sum_y = 0;
    int sum_xy = 0;
    for (i = 0; i < n; i++) {
        sum_x += samples[i].x;
        sum_y += samples[i].y;
        sum_xy += samples[i].x * samples[i].y;
    }
    double mean_x = (double)sum_x / n;
    double mean_y = (double)sum_y / n;
    double mean_xy = (double)sum_xy / n;
    printf("Mean X: %f\n", mean_x);
    printf("Mean Y: %f\n", mean_y);
    printf("Mean XY: %f\n", mean_xy);
}

int main() {
    int i;
    struct sample samples[N];
    init_samples(samples, N);
    generate_data(samples, N);
    compute_stats(samples, N);
    return 0;
}