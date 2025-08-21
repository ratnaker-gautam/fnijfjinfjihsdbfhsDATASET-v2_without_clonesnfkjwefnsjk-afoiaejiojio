//Falcon-180B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_SAMPLES 1000000

int main() {
    int i, j, n, sum = 0;
    double mean, variance, standard_deviation;
    double data[MAX_SIZE];
    double sample_mean[MAX_SAMPLES];
    double sample_variance[MAX_SAMPLES];
    double sample_std_dev[MAX_SAMPLES];
    double confidence_interval[MAX_SAMPLES];

    // Generate random data
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = (double) rand() / RAND_MAX;
    }

    // Calculate mean and variance of data
    for (i = 0; i < MAX_SIZE; i++) {
        sum += data[i];
    }
    mean = sum / MAX_SIZE;

    for (i = 0; i < MAX_SIZE; i++) {
        sum += pow(data[i] - mean, 2);
    }
    variance = sum / MAX_SIZE;

    // Calculate standard deviation of data
    standard_deviation = sqrt(variance);

    // Calculate mean, variance, and standard deviation of samples
    for (i = 0; i < MAX_SAMPLES; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            sample_mean[i] += data[j];
        }
        sample_mean[i] /= MAX_SIZE;

        for (j = 0; j < MAX_SIZE; j++) {
            sample_variance[i] += pow(data[j] - sample_mean[i], 2);
        }
        sample_variance[i] /= MAX_SIZE;

        for (j = 0; j < MAX_SIZE; j++) {
            sample_std_dev[i] += pow(data[j] - sample_mean[i], 2);
        }
        sample_std_dev[i] = sqrt(sample_std_dev[i] / MAX_SIZE);

        for (j = 0; j < MAX_SIZE; j++) {
            confidence_interval[i] += pow(data[j] - sample_mean[i], 2);
        }
        confidence_interval[i] = sqrt(confidence_interval[i] / MAX_SIZE);
    }

    // Print results
    printf("Mean of data: %.4f\n", mean);
    printf("Variance of data: %.4f\n", variance);
    printf("Standard deviation of data: %.4f\n", standard_deviation);

    printf("\nMean, variance, and standard deviation of samples:\n");
    for (i = 0; i < MAX_SAMPLES; i++) {
        printf("Sample %d:\n", i + 1);
        printf("Mean: %.4f\n", sample_mean[i]);
        printf("Variance: %.4f\n", sample_variance[i]);
        printf("Standard deviation: %.4f\n", sample_std_dev[i]);
        printf("95% confidence interval: [%.4f, %.4f]\n\n", sample_mean[i] - 1.96 * sample_std_dev[i], sample_mean[i] + 1.96 * sample_std_dev[i]);
    }

    return 0;
}