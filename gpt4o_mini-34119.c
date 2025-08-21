//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define ARRAY_SIZE 10

// Function prototypes
void fillArrayWithRandomNumbers(int arr[], int size);
void displayArray(int arr[], int size);
double calculateMean(int arr[], int size);
double calculateMedian(int arr[], int size);
double calculateStandardDeviation(int arr[], int size, double mean);
void sortArray(int arr[], int size);
void varianceAndClassify(int arr[], int size, double mean, double stdDev);
void displayHistogram(int arr[], int size);

int main() {
    int numbers[ARRAY_SIZE];
    srand(time(0)); // Seed random number generator

    fillArrayWithRandomNumbers(numbers, ARRAY_SIZE);
    printf("Generated Array:\n");
    displayArray(numbers, ARRAY_SIZE);

    double mean = calculateMean(numbers, ARRAY_SIZE);
    printf("Mean: %.2f\n", mean);

    double median = calculateMedian(numbers, ARRAY_SIZE);
    printf("Median: %.2f\n", median);

    double stdDev = calculateStandardDeviation(numbers, ARRAY_SIZE, mean);
    printf("Standard Deviation: %.2f\n", stdDev);

    varianceAndClassify(numbers, ARRAY_SIZE, mean, stdDev);

    printf("Histogram:\n");
    displayHistogram(numbers, ARRAY_SIZE);

    return 0;
}

void fillArrayWithRandomNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

double calculateMean(int arr[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

double calculateMedian(int arr[], int size) {
    sortArray(arr, size);
    if (size % 2 == 0) {
        return (arr[size / 2 - 1] + arr[size / 2]) / 2.0;
    } else {
        return arr[size / 2];
    }
}

void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

double calculateStandardDeviation(int arr[], int size, double mean) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sqrt(sum / size);
}

void varianceAndClassify(int arr[], int size, double mean, double stdDev) {
    printf("Classifying Numbers based on Mean and Standard Deviation:\n");
    for (int i = 0; i < size; i++) {
        if (arr[i] < mean - stdDev) {
            printf("%d is significantly lower than average\n", arr[i]);
        } else if (arr[i] > mean + stdDev) {
            printf("%d is significantly higher than average\n", arr[i]);
        } else {
            printf("%d is within one standard deviation of the average\n", arr[i]);
        }
    }
}

void displayHistogram(int arr[], int size) {
    int frequency[10] = {0}; // For values from 0-99, we need 10 bins

    // Populate the frequency array
    for (int i = 0; i < size; i++) {
        frequency[arr[i] / 10]++;
    }

    // Display histogram
    for (int i = 0; i < 10; i++) {
        printf("%2d0-%2d9: ", i, i+1);
        for (int j = 0; j < frequency[i]; j++) {
            printf("*");
        }
        printf(" (%d)\n", frequency[i]);
    }
}