//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 100000
#define MIN_NUMBER -100000

// Function to check if the input is a valid number
int is_valid_number(int num) {
    if (num < MIN_NUMBER || num > MAX_NUMBER) {
        return 0;
    }
    return 1;
}

// Function to calculate the arithmetic mean
double calculate_mean(int arr[], int size) {
    int i, sum = 0;
    for (i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

// Function to calculate the standard deviation
double calculate_stddev(int arr[], int size) {
    int i, sum = 0, avg = 0;
    for (i = 0; i < size; i++) {
        sum += pow(arr[i] - avg, 2);
        avg = calculate_mean(arr, size);
    }
    return sqrt(sum / (size - 1));
}

int main() {
    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Check if the input is a valid number
    if (!is_valid_number(arr[0])) {
        printf("Invalid input! Please enter a valid number.\n");
        return 1;
    }

    // Calculate the arithmetic mean
    double mean = calculate_mean(arr, size);
    printf("Arithmetic mean: %f\n", mean);

    // Calculate the standard deviation
    double stddev = calculate_stddev(arr, size);
    printf("Standard deviation: %f\n", stddev);

    return 0;
}