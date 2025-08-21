//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: paranoid
#include <stdio.h>

// Define a function to calculate the absolute value of a number
int abs(int num) {
    if (num < 0) {
        return -num;
    } else {
        return num;
    }
}

// Define a function to calculate the square of a number
int square(int num) {
    return num * num;
}

// Define a function to calculate the sum of an array of integers
int sumArray(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Define a function to calculate the mean of an array of integers
double meanArray(int arr[], int size) {
    int sum = sumArray(arr, size);
    return (double)sum / size;
}

// Define a function to calculate the standard deviation of an array of integers
double stdDev(int arr[], int size) {
    int mean = meanArray(arr, size);
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += abs(arr[i] - mean) * abs(arr[i] - mean);
    }
    return sqrt(sum / size);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    
    // Calculate the mean and standard deviation of the array
    double mean = meanArray(arr, size);
    double stdDeviation = stdDev(arr, size);
    
    // Print the results
    printf("Mean: %.2f\n", mean);
    printf("Standard deviation: %.2f\n", stdDeviation);
    
    return 0;
}