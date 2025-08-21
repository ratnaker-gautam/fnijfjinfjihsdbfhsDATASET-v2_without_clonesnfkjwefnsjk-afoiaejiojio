//GEMINI-pro DATASET v1.0 Category: System administration ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000

// Declare the structure of a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// Declare the function to generate random data points
void generate_data(DataPoint *data, int size) {
    for (int i = 0; i < size; i++) {
        data[i].x = (double)rand() / (double)RAND_MAX;
        data[i].y = (double)rand() / (double)RAND_MAX;
    }
}

// Declare the function to calculate the mean of a data set
double calculate_mean(DataPoint *data, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += data[i].x;
    }
    return sum / (double)size;
}

// Declare the function to calculate the variance of a data set
double calculate_variance(DataPoint *data, int size) {
    double mean = calculate_mean(data, size);
    double sum_of_squares = 0.0;
    for (int i = 0; i < size; i++) {
        sum_of_squares += (data[i].x - mean) * (data[i].x - mean);
    }
    return sum_of_squares / (double)(size - 1);
}

// Declare the function to calculate the standard deviation of a data set
double calculate_standard_deviation(DataPoint *data, int size) {
    return sqrt(calculate_variance(data, size));
}

// Declare the function to print the results
void print_results(DataPoint *data, int size) {
    printf("Mean: %.2f\n", calculate_mean(data, size));
    printf("Variance: %.2f\n", calculate_variance(data, size));
    printf("Standard deviation: %.2f\n", calculate_standard_deviation(data, size));
}

// Declare the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a data set
    DataPoint data[MAX_SIZE];
    generate_data(data, MAX_SIZE);

    // Print the results
    print_results(data, MAX_SIZE);

    return 0;
}