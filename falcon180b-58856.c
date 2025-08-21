//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random double between min and max (inclusive)
double rand_double(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

// Function to calculate the average of an array of numbers
double calculate_average(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

// Function to calculate the standard deviation of an array of numbers
double calculate_std_dev(int arr[], int size) {
    double avg = calculate_average(arr, size);
    double sum_of_squares = 0;
    for (int i = 0; i < size; i++) {
        sum_of_squares += pow((arr[i] - avg), 2);
    }
    return sqrt(sum_of_squares / size);
}

int main() {
    int size = 10;
    int arr[size];

    // Populate the array with random numbers between 1 and 100
    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, 100);
    }

    // Calculate the average and standard deviation of the array
    double avg = calculate_average(arr, size);
    double std_dev = calculate_std_dev(arr, size);

    // Print the results
    printf("Average: %.2f\n", avg);
    printf("Standard Deviation: %.2f\n", std_dev);

    return 0;
}