//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the size of the array
#define SIZE 10

// Function to generate a random number
double generateRandomNumber() {
    return rand() / (double) RAND_MAX;
}

// Function to calculate the mean of an array of doubles
double calculateMean(double array[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum / size;
}

// Function to calculate the standard deviation of an array of doubles
double calculateStandardDeviation(double array[], int size) {
    double mean = calculateMean(array, size);
    double varianceSum = 0.0;
    for (int i = 0; i < size; i++) {
        varianceSum += pow(array[i] - mean, 2.0);
    }
    double variance = varianceSum / size;
    return sqrt(variance);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Create an array of doubles with random values between 0 and 100
    double array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = generateRandomNumber() * 100.0;
    }

    // Print the array
    printf("Random array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%f ", array[i]);
    }
    printf("\n");

    // Calculate the mean and standard deviation of the array
    double mean = calculateMean(array, SIZE);
    double standardDeviation = calculateStandardDeviation(array, SIZE);

    // Print the results
    printf("Mean: %f\n", mean);
    printf("Standard deviation: %f\n", standardDeviation);

    return 0;
}