//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 10000000

// Function prototypes
void generate_data(float *data);
void sort_data(float *data);
void compute_stats(float *data, float *mean, float *stddev);

int main() {
    float data[N];
    float mean, stddev;
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    generate_data(data);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to generate data: %lf seconds\n", cpu_time_used);

    start = clock();
    sort_data(data);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to sort data: %lf seconds\n", cpu_time_used);

    start = clock();
    compute_stats(data, &mean, &stddev);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken to compute stats: %lf seconds\n", cpu_time_used);

    printf("Mean: %f\n", mean);
    printf("Standard deviation: %f\n", stddev);

    return 0;
}

void generate_data(float *data) {
    int i;
    for (i = 0; i < N; i++) {
        data[i] = rand() % 100;
    }
}

void sort_data(float *data) {
    int i, j;
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                float temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void compute_stats(float *data, float *mean, float *stddev) {
    int i;
    float sum = 0;
    *mean = 0;

    for (i = 0; i < N; i++) {
        sum += data[i];
    }

    *mean = sum / N;

    float diff_sum = 0;

    for (i = 0; i < N; i++) {
        diff_sum += pow(data[i] - *mean, 2);
    }

    *stddev = sqrt(diff_sum / N);
}