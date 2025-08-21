//Falcon-180B DATASET v1.0 Category: Error handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 1000
#define MIN_DATA_POINTS 2

// Function to calculate the mean of an array of numbers
double calculate_mean(double* data, int num_data_points) {
    double sum = 0;
    for (int i = 0; i < num_data_points; i++) {
        sum += data[i];
    }
    return sum / num_data_points;
}

// Function to calculate the standard deviation of an array of numbers
double calculate_standard_deviation(double* data, int num_data_points) {
    double mean = calculate_mean(data, num_data_points);
    double sum_squares = 0;
    for (int i = 0; i < num_data_points; i++) {
        sum_squares += pow(data[i] - mean, 2);
    }
    return sqrt(sum_squares / num_data_points);
}

int main() {
    double data[MAX_DATA_POINTS];
    int num_data_points = 0;

    // Prompt user for data
    printf("Enter data points (type 'done' when finished):\n");
    while (num_data_points < MIN_DATA_POINTS && scanf("%lf", &data[num_data_points]) == 1) {
        if (strcmp(data[num_data_points], "done")!= 0) {
            num_data_points++;
        }
    }

    // Check if enough data was entered
    if (num_data_points < MIN_DATA_POINTS) {
        printf("Not enough data entered.\n");
        return 1;
    }

    // Calculate mean and standard deviation
    double mean = calculate_mean(data, num_data_points);
    double standard_deviation = calculate_standard_deviation(data, num_data_points);

    // Print results
    printf("Mean: %.2lf\n", mean);
    printf("Standard Deviation: %.2lf\n", standard_deviation);

    return 0;
}