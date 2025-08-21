//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SAMPLE_SIZE 100

// Function to generate random data 
void generate_data(double data[], int size) {
    for(int i = 0; i < size; i++) {
        data[i] = (double)(rand() % 1000) / 10;  // Random floating-point numbers between 0.0 and 99.9
    }
}

// Function to calculate the mean of the data
double calculate_mean(double data[], int size) {
    double sum = 0.0;
    for(int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

// Function to calculate the variance of the data
double calculate_variance(double data[], int size, double mean) {
    double variance_sum = 0.0;
    for(int i = 0; i < size; i++) {
        variance_sum += (data[i] - mean) * (data[i] - mean);
    }
    return variance_sum / size;  // population variance
}

// Function to calculate the standard deviation of the data
double calculate_standard_deviation(double variance) {
    return sqrt(variance);
}

// Function to print statistical results
void print_statistics(double data[], int size) {
    double mean = calculate_mean(data, size);
    double variance = calculate_variance(data, size, mean);
    double std_dev = calculate_standard_deviation(variance);

    printf("Statistical Analysis of Random Data:\n");
    printf("-----------------------------------\n");
    printf("Sample Size: %d\n", size);
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std_dev);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array to hold the sample data
    double data[SAMPLE_SIZE];

    // Generate random data
    generate_data(data, SAMPLE_SIZE);

    // Print the generated data
    printf("Generated Data:\n");
    for(int i = 0; i < SAMPLE_SIZE; i++) {
        printf("%.2f ", data[i]);
    }
    printf("\n\n");

    // Perform statistical analysis and print results
    print_statistics(data, SAMPLE_SIZE);

    return 0;
}