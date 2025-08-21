//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: recursive
#include <stdio.h>
#include <math.h>

// Recursive function to calculate the sum of squares of a sequence of numbers
double sum_of_squares(double *arr, int n) {
    if (n == 0) {
        return 0;
    } else {
        return arr[n - 1] * arr[n - 1] + sum_of_squares(arr, n - 1);
    }
}

// Recursive function to calculate the root mean square of a sequence of numbers
double rms(double *arr, int n) {
    if (n == 0) {
        return 0;
    } else {
        return sqrt(sum_of_squares(arr, n) / n);
    }
}

// Recursive function to calculate the maximum value of a sequence of numbers
double max(double *arr, int n) {
    if (n == 0) {
        return arr[0];
    } else {
        return fmax(arr[n - 1], max(arr, n - 1));
    }
}

// Recursive function to calculate the minimum value of a sequence of numbers
double min(double *arr, int n) {
    if (n == 0) {
        return arr[0];
    } else {
        return fmin(arr[n - 1], min(arr, n - 1));
    }
}

int main() {
    // Initialize an array of numbers
    double arr[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Calculate the sum of squares of the numbers
    double sum_of_squares_result = sum_of_squares(arr, n);

    // Calculate the root mean square of the numbers
    double rms_result = rms(arr, n);

    // Calculate the maximum value of the numbers
    double max_result = max(arr, n);

    // Calculate the minimum value of the numbers
    double min_result = min(arr, n);

    // Print the results
    printf("Sum of squares: %f\n", sum_of_squares_result);
    printf("Root mean square: %f\n", rms_result);
    printf("Maximum value: %f\n", max_result);
    printf("Minimum value: %f\n", min_result);

    return 0;
}