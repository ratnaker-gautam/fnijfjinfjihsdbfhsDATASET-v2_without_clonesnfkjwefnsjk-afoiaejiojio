//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUMBERS 10
#define MAX_ITERATIONS 100

void generateNumbers(int *arr, int size);
void printArray(int *arr, int size);
double calculateMean(int *arr, int size);
double calculateStandardDeviation(int *arr, int size, double mean);
void sortArray(int *arr, int size);
void mysticalMathTransform(int *arr, int size);
void printStatistics(int *arr, int size);
void magicalMysteryFunction(int *arr, int size, int iterations);

int main() {
    srand(time(NULL));
    int numbers[MAX_NUMBERS];

    printf("Welcome to the Mind-Bending Math Program!\n\n");

    generateNumbers(numbers, MAX_NUMBERS);
    printf("Randomly generated numbers:\n");
    printArray(numbers, MAX_NUMBERS);
    
    printStatistics(numbers, MAX_NUMBERS);
    
    mysticalMathTransform(numbers, MAX_NUMBERS);
    printf("\nAfter mystical transformation:\n");
    printArray(numbers, MAX_NUMBERS);
    
    magicalMysteryFunction(numbers, MAX_NUMBERS, MAX_ITERATIONS);
    
    printf("\nFinal Magical Output:\n");
    printArray(numbers, MAX_NUMBERS);

    return 0;
}

void generateNumbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Generate random numbers between 0 and 99
    }
}

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

double calculateMean(int *arr, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

double calculateStandardDeviation(int *arr, int size, double mean) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - mean, 2);
    }
    return sqrt(sum / size);
}

void sortArray(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void mysticalMathTransform(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = (int)(sin(arr[i]) * 100) ^ (i + 1);
    }
}

void printStatistics(int *arr, int size) {
    double mean = calculateMean(arr, size);
    double stdDev = calculateStandardDeviation(arr, size, mean);
    
    printf("Mean: %.2lf\n", mean);
    printf("Standard Deviation: %.2lf\n", stdDev);
}

void magicalMysteryFunction(int *arr, int size, int iterations) {
    for (int i = 0; i < iterations; i++) {
        int index = rand() % size;
        arr[index] = (arr[index] * 3 + 7) % 100; // A strange transformation
        sortArray(arr, size);
    }
}