//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 1000000
#define REPS 10

struct sample {
    double x;
    double y;
};

void generate_samples(struct sample *samples, int n) {
    int i;
    for (i = 0; i < n; i++) {
        samples[i].x = (double)rand() / RAND_MAX;
        samples[i].y = (double)rand() / RAND_MAX;
    }
}

double compute_statistics(struct sample *samples, int n) {
    double mean_x = 0;
    double mean_y = 0;
    double var_x = 0;
    double var_y = 0;
    double correlation = 0;

    for (int i = 0; i < n; i++) {
        mean_x += samples[i].x;
        mean_y += samples[i].y;
        var_x += (samples[i].x - mean_x) * (samples[i].x - mean_x);
        var_y += (samples[i].y - mean_y) * (samples[i].y - mean_y);
        correlation += (samples[i].x - mean_x) * (samples[i].y - mean_y);
    }

    mean_x /= n;
    mean_y /= n;
    var_x /= n;
    var_y /= n;
    correlation /= n;

    return mean_x, mean_y, var_x, var_y, correlation;
}

int main() {
    srand(time(NULL));

    int i;
    struct sample samples[N];

    for (i = 0; i < N; i++) {
        generate_samples(&samples[i], 1);
    }

    for (i = 0; i < REPS; i++) {
        double mean_x, mean_y, var_x, var_y, correlation;
        mean_x, mean_y, var_x, var_y, correlation = compute_statistics(samples, N);

        printf("Rep %d: mean_x = %f, mean_y = %f, var_x = %f, var_y = %f, correlation = %f\n",
               i + 1, mean_x, mean_y, var_x, var_y, correlation);
    }

    return 0;
}