//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of temperature readings to collect
#define NUM_READINGS 100

// Define the minimum and maximum temperature values
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the number of bins in the histogram
#define NUM_BINS 10

// Define the width of each bin
#define BIN_WIDTH (MAX_TEMP - MIN_TEMP) / NUM_BINS

// Create an array to store the temperature readings
int readings[NUM_READINGS];

// Create an array to store the histogram data
int histogram[NUM_BINS];

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the temperature readings
    for (int i = 0; i < NUM_READINGS; i++) {
        readings[i] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    }

    // Calculate the mean temperature
    double mean = 0;
    for (int i = 0; i < NUM_READINGS; i++) {
        mean += readings[i];
    }
    mean /= NUM_READINGS;

    // Calculate the standard deviation of the temperature
    double std_dev = 0;
    for (int i = 0; i < NUM_READINGS; i++) {
        std_dev += (readings[i] - mean) * (readings[i] - mean);
    }
    std_dev /= NUM_READINGS;
    std_dev = sqrt(std_dev);

    // Calculate the histogram
    for (int i = 0; i < NUM_BINS; i++) {
        histogram[i] = 0;
    }
    for (int i = 0; i < NUM_READINGS; i++) {
        int bin = (readings[i] - MIN_TEMP) / BIN_WIDTH;
        histogram[bin]++;
    }

    // Print the results
    printf("Mean temperature: %.2f\n", mean);
    printf("Standard deviation: %.2f\n", std_dev);
    printf("Histogram:\n");
    for (int i = 0; i < NUM_BINS; i++) {
        printf("%d-%d: %d\n", MIN_TEMP + i * BIN_WIDTH, MIN_TEMP + (i + 1) * BIN_WIDTH - 1, histogram[i]);
    }

    return 0;
}