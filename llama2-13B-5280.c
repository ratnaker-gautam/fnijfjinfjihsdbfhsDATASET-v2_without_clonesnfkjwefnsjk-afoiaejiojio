//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10000 // number of data points
#define M 100 // number of variables

// generate random data
float x[N];
float y[N];

void init_data() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (float)rand() / RAND_MAX;
        y[i] = (float)rand() / RAND_MAX;
    }
}

// calculate mean and standard deviation
float mean_x, mean_y;
float std_dev_x, std_dev_y;

void calculate_stats() {
    int i;
    float sum_x = 0, sum_y = 0;

    for (i = 0; i < N; i++) {
        sum_x += x[i];
        sum_y += y[i];
    }

    mean_x = sum_x / N;
    mean_y = sum_y / N;

    sum_x = 0;
    sum_y = 0;

    for (i = 0; i < N; i++) {
        float diff = x[i] - mean_x;
        sum_x += diff * diff;
        sum_y += (y[i] - mean_y) * (y[i] - mean_y);
    }

    std_dev_x = sqrt(sum_x / N);
    std_dev_y = sqrt(sum_y / N);
}

// generate a new data point
void generate_new_data() {
    int i;
    float new_x, new_y;

    for (i = 0; i < N; i++) {
        new_x = mean_x + (float)rand() / RAND_MAX * std_dev_x;
        new_y = mean_y + (float)rand() / RAND_MAX * std_dev_y;

        x[i] = new_x;
        y[i] = new_y;
    }
}

int main() {
    srand(time(NULL)); // initialize random number generator

    init_data(); // generate initial data
    calculate_stats(); // calculate mean and standard deviation

    for (int i = 0; i < 100; i++) {
        generate_new_data(); // generate new data point
    }

    return 0;
}