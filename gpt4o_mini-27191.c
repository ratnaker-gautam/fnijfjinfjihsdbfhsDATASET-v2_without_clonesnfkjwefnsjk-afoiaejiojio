//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000  // Size of the dataset
#define NUM_BINS 10  // Number of bins for histogram

void generate_random_data(double data[], int n);
void calculate_mean_variance(double data[], int n, double* mean, double* variance);
void calculate_histogram(double data[], int n, int bins[], int num_bins, double min_val, double max_val);
void print_histogram(int bins[], int num_bins, double min_val, double bin_width);

int main() {
    double data[N];
    double mean, variance;

    // Step 1: Generate random data
    generate_random_data(data, N);

    // Step 2: Calculate mean and variance
    calculate_mean_variance(data, N, &mean, &variance);
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);

    // Step 3: Calculate histogram
    int bins[NUM_BINS] = {0};
    double min_val = data[0];
    double max_val = data[0];

    // Find min and max
    for (int i = 1; i < N; i++) {
        if (data[i] < min_val) {
            min_val = data[i];
        }
        if (data[i] > max_val) {
            max_val = data[i];
        }
    }

    double bin_width = (max_val - min_val) / NUM_BINS;
    calculate_histogram(data, N, bins, NUM_BINS, min_val, max_val);

    // Step 4: Print histogram
    print_histogram(bins, NUM_BINS, min_val, bin_width);

    return 0;
}

// Function to generate random data
void generate_random_data(double data[], int n) {
    srand(time(0)); // Seed for random number generation
    for (int i = 0; i < n; i++) {
        data[i] = ((double)rand() / RAND_MAX) * 100; // Random data in range [0, 100]
    }
}

// Function to calculate mean and variance
void calculate_mean_variance(double data[], int n, double* mean, double* variance) {
    double sum = 0.0;
    double sum_sq = 0.0;

    for (int i = 0; i < n; i++) {
        sum += data[i];
        sum_sq += data[i] * data[i];
    }

    *mean = sum / n;
    *variance = (sum_sq / n) - (*mean * *mean);
}

// Function to calculate histogram
void calculate_histogram(double data[], int n, int bins[], int num_bins, double min_val, double max_val) {
    for (int i = 0; i < n; i++) {
        int bin_index = (int)((data[i] - min_val) / ((max_val - min_val) / num_bins));
        if (bin_index == num_bins) {
            bin_index--; // Correcting for edge case where data equals max_val
        }
        bins[bin_index]++;
    }
}

// Function to print histogram
void print_histogram(int bins[], int num_bins, double min_val, double bin_width) {
    printf("\nHistogram:\n");
    for (int i = 0; i < num_bins; i++) {
        double bin_start = min_val + i * bin_width;
        double bin_end = bin_start + bin_width;
        printf("[%.2f - %.2f]: ", bin_start, bin_end);
        for (int j = 0; j < bins[i]; j++) {
            printf("*");
        }
        printf(" (%d)\n", bins[i]); // Print number of entries in the bin
    }
}