//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the signal processing functions
float compute_mean(float *signal, int length);
float compute_variance(float *signal, int length, float mean);
float compute_standard_deviation(float *signal, int length, float mean);
float compute_correlation(float *signal1, float *signal2, int length);

// Define the main function
int main() {
    // Initialize the signal arrays
    float signal1[] = {1, 2, 3, 4, 5};
    float signal2[] = {2, 4, 6, 8, 10};

    // Compute the mean of signal1
    float mean1 = compute_mean(signal1, 5);
    printf("Mean of signal1: %f\n", mean1);

    // Compute the variance of signal1
    float variance1 = compute_variance(signal1, 5, mean1);
    printf("Variance of signal1: %f\n", variance1);

    // Compute the standard deviation of signal1
    float std_dev1 = compute_standard_deviation(signal1, 5, mean1);
    printf("Standard deviation of signal1: %f\n", std_dev1);

    // Compute the correlation between signal1 and signal2
    float correlation = compute_correlation(signal1, signal2, 5);
    printf("Correlation between signal1 and signal2: %f\n", correlation);

    return 0;
}

// Function to compute the mean of a signal
float compute_mean(float *signal, int length) {
    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += signal[i];
    }
    return sum / length;
}

// Function to compute the variance of a signal
float compute_variance(float *signal, int length, float mean) {
    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += pow(signal[i] - mean, 2);
    }
    return sum / length;
}

// Function to compute the standard deviation of a signal
float compute_standard_deviation(float *signal, int length, float mean) {
    return sqrt(compute_variance(signal, length, mean));
}

// Function to compute the correlation between two signals
float compute_correlation(float *signal1, float *signal2, int length) {
    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += signal1[i] * signal2[i];
    }
    return sum / (sqrt(compute_variance(signal1, length, 0)) * sqrt(compute_variance(signal2, length, 0)));
}