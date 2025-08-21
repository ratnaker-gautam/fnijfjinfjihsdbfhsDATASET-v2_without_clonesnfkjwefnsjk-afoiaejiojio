//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 10
#define MAX_RANDOM 100

// Function prototypes
void fillArray(int arr[], int size);
void printArray(int arr[], int size);
double calculateMean(int arr[], int size);
double calculateVariance(int arr[], int size, double mean);
double calculateStandardDeviation(double variance);
void sortArray(int arr[], int size);
void findMinMax(int arr[], int size, int *min, int *max);

int main() {
    int numbers[ARRAY_SIZE];
    double mean, variance, stdDev;
    int minVal, maxVal;

    // Seed the random number generator
    srand(time(NULL));

    // Step 1: Fill the array with random numbers
    fillArray(numbers, ARRAY_SIZE);

    // Step 2: Print the array
    printf("Generated Array:\n");
    printArray(numbers, ARRAY_SIZE);

    // Step 3: Calculate the mean
    mean = calculateMean(numbers, ARRAY_SIZE);
    printf("Mean: %.2f\n", mean);

    // Step 4: Calculate the variance
    variance = calculateVariance(numbers, ARRAY_SIZE, mean);
    printf("Variance: %.2f\n", variance);

    // Step 5: Calculate the standard deviation
    stdDev = calculateStandardDeviation(variance);
    printf("Standard Deviation: %.2f\n", stdDev);

    // Step 6: Find minimum and maximum values
    findMinMax(numbers, ARRAY_SIZE, &minVal, &maxVal);
    printf("Minimum Value: %d\n", minVal);
    printf("Maximum Value: %d\n", maxVal);

    // Step 7: Sort the array
    sortArray(numbers, ARRAY_SIZE);
    printf("Sorted Array:\n");
    printArray(numbers, ARRAY_SIZE);

    return 0;
}

// Function to fill an array with random integers
void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_RANDOM; // Random numbers between 0 and MAX_RANDOM
    }
}

// Function to print the contents of an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to calculate the mean of the array
double calculateMean(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

// Function to calculate the variance of the array
double calculateVariance(int arr[], int size, double mean) {
    double variance = 0.0;
    for (int i = 0; i < size; i++) {
        variance += pow(arr[i] - mean, 2);
    }
    return variance / size;
}

// Function to calculate the standard deviation
double calculateStandardDeviation(double variance) {
    return sqrt(variance);
}

// Function to find minimum and maximum values in the array
void findMinMax(int arr[], int size, int *min, int *max) {
    *min = arr[0];
    *max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < *min) {
            *min = arr[i];
        }
        if (arr[i] > *max) {
            *max = arr[i];
        }
    }
}

// Function to sort the array using Bubble Sort algorithm
void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap the elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}