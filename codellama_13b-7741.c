//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between 0 and 1
double random_number(void) {
    return (double)rand() / RAND_MAX;
}

// Function to calculate the average of an array of integers
double average(int *arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function to calculate the standard deviation of an array of integers
double standard_deviation(int *arr, int n) {
    double mean = average(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sqrt(sum / (n - 1));
}

// Function to generate an array of integers with a given mean and standard deviation
void generate_array(int *arr, int n, double mean, double stddev) {
    for (int i = 0; i < n; i++) {
        arr[i] = (int)(random_number() * stddev + mean);
    }
}

int main(void) {
    // Initialize random seed
    srand(time(NULL));

    // Generate an array of integers with a mean of 10 and a standard deviation of 5
    int arr[10];
    generate_array(arr, 10, 10, 5);

    // Calculate the average and standard deviation of the array
    double avg = average(arr, 10);
    double stddev = standard_deviation(arr, 10);

    // Print the results
    printf("Average: %.2f\n", avg);
    printf("Standard Deviation: %.2f\n", stddev);

    return 0;
}