//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_VALUE -10
#define MAX_VALUE 10

// Statistical functions
double mean(double arr[], int size);
double median(double arr[], int size);
double standardDeviation(double arr[], int size);

int main() {
    int i, j, numTests = 10;
    double arr[MAX_LENGTH], meanValue, medianValue, stdDevValue;

    // Generate random data
    for (i = 0; i < MAX_LENGTH; i++) {
        arr[i] = (double)rand() / RAND_MAX * (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
    }

    // Calculate statistical values
    meanValue = mean(arr, MAX_LENGTH);
    medianValue = median(arr, MAX_LENGTH);
    stdDevValue = standardDeviation(arr, MAX_LENGTH);

    // Print results
    for (i = 0; i < numTests; i++) {
        printf("Test %d:", i + 1);
        for (j = 0; j < MAX_LENGTH; j++) {
            printf(" %6.2f", arr[j]);
        }
        printf("\n");
    }

    printf("Mean: %6.2f\n", meanValue);
    printf("Median: %6.2f\n", medianValue);
    printf("Standard Deviation: %6.2f\n", stdDevValue);

    return 0;
}

// Statistical functions
double mean(double arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

double median(double arr[], int size) {
    int mid = size / 2;
    if (size % 2 == 0) {
        return (arr[mid] + arr[mid - 1]) / 2;
    } else {
        return arr[mid];
    }
}

double standardDeviation(double arr[], int size) {
    double sum = 0, avg = mean(arr, size);
    for (int i = 0; i < size; i++) {
        double diff = arr[i] - avg;
        sum += diff * diff;
    }
    return sqrt(sum / size);
}