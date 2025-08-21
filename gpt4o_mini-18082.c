//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100

// Function to generate random integers
void generateRandomNumbers(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to calculate the sum of elements
int calculateSum(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to calculate the average
double calculateAverage(int *array, int size) {
    return (double)calculateSum(array, size) / size;
}

// Function to calculate the variance
double calculateVariance(int *array, int size, double mean) {
    double variance = 0.0;
    for (int i = 0; i < size; i++) {
        variance += pow(array[i] - mean, 2);
    }
    return variance / size;
}

// Function to calculate the standard deviation
double calculateStandardDeviation(double variance) {
    return sqrt(variance);
}

// Function to find the maximum value in the array
int findMax(int *array, int size) {
    int maxValue = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > maxValue) {
            maxValue = array[i];
        }
    }
    return maxValue;
}

// Function to find the minimum value in the array
int findMin(int *array, int size) {
    int minValue = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < minValue) {
            minValue = array[i];
        }
    }
    return minValue;
}

// Function to display the array contents
void displayArray(int *array, int size) {
    printf("Array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int numbers[ARRAY_SIZE];
    srand(time(NULL)); // Seed for random number generation

    // Generate random numbers
    generateRandomNumbers(numbers, ARRAY_SIZE);
    displayArray(numbers, ARRAY_SIZE);

    // Calculate arithmetic statistics
    int sum = calculateSum(numbers, ARRAY_SIZE);
    double mean = calculateAverage(numbers, ARRAY_SIZE);
    double variance = calculateVariance(numbers, ARRAY_SIZE, mean);
    double stddev = calculateStandardDeviation(variance);
    int max = findMax(numbers, ARRAY_SIZE);
    int min = findMin(numbers, ARRAY_SIZE);

    // Display results
    printf("Sum: %d\n", sum);
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", stddev);
    printf("Maximum Value: %d\n", max);
    printf("Minimum Value: %d\n", min);

    // Bonus: Arithmetic operations on mean
    double multiplied = mean * 2;
    double divided = mean / 2;
    printf("Mean multiplied by 2: %.2f\n", multiplied);
    printf("Mean divided by 2: %.2f\n", divided);

    return 0;
}