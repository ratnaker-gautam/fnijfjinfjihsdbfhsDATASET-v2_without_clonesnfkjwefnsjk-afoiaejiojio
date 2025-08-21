//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// RSSI to dBm conversion formula
#define RSSI_TO_DBM(rssi) (rssi + 100)

// Maximum signal strength in dBm
#define MAX_SIGNAL_STRENGTH -30

// Minimum signal strength in dBm
#define MIN_SIGNAL_STRENGTH -90

// Number of samples to take
#define NUM_SAMPLES 100

// Function to calculate the average signal strength
double avg_rssi(int *rssi_values, int num_samples) {
    double sum = 0;
    for (int i = 0; i < num_samples; i++) {
        sum += rssi_values[i];
    }
    return sum / num_samples;
}

// Function to calculate the standard deviation of the signal strength
double std_dev_rssi(int *rssi_values, int num_samples) {
    double avg = avg_rssi(rssi_values, num_samples);
    double sum_of_squares = 0;
    for (int i = 0; i < num_samples; i++) {
        sum_of_squares += pow(rssi_values[i] - avg, 2);
    }
    return sqrt(sum_of_squares / (num_samples - 1));
}

// Function to print the signal strength statistics
void print_rssi_stats(int *rssi_values, int num_samples) {
    double avg = avg_rssi(rssi_values, num_samples);
    double std_dev = std_dev_rssi(rssi_values, num_samples);
    printf("Average signal strength: %.2f dBm\n", avg);
    printf("Standard deviation of signal strength: %.2f dBm\n", std_dev);
}

int main() {
    // Initialize the array of RSSI values
    int rssi_values[NUM_SAMPLES];

    // Generate random RSSI values
    for (int i = 0; i < NUM_SAMPLES; i++) {
        rssi_values[i] = rand() % (MAX_SIGNAL_STRENGTH - MIN_SIGNAL_STRENGTH + 1) + MIN_SIGNAL_STRENGTH;
    }

    // Convert RSSI values to dBm
    for (int i = 0; i < NUM_SAMPLES; i++) {
        rssi_values[i] = RSSI_TO_DBM(rssi_values[i]);
    }

    // Print the signal strength statistics
    print_rssi_stats(rssi_values, NUM_SAMPLES);

    return 0;
}