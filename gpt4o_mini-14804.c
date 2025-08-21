//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

// Function to initialize an array with random numbers
void initializeArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;  // Random numbers between 0 and 99
    }
}

// Function to compute the sum of all elements in an array
long long computeSum(int *array, int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to compute the average of all elements in an array
double computeAverage(int *array, int size) {
    long long sum = computeSum(array, size);
    return (double)sum / size;
}

// Function to find the maximum value in an array
int findMax(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int findMin(int *array, int size) {
    int min = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Function to time another function execution
double timeFunction(void (*func)(int*, int), int *array, int size) {
    clock_t start = clock();
    func(array, size);
    clock_t end = clock();
    return ((double)(end - start) / CLOCKS_PER_SEC);
}

// Function to print results in a cheerful way
void printResults(long long sum, double avg, int max, int min, double timeTaken) {
    printf("🎉 Benchmarking Results! 🎉\n");
    printf("🏆 Sum of Array: %lld\n", sum);
    printf("🎯 Average of Array: %.2f\n", avg);
    printf("📈 Maximum Value in Array: %d\n", max);
    printf("📉 Minimum Value in Array: %d\n", min);
    printf("⏰ Time Taken for Calculating Sum: %.6f seconds\n", timeTaken);
    printf("🌈 Have a great day with coding! 🌈\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int *array = (int *)malloc(SIZE * sizeof(int));  // Dynamic memory allocation

    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;  // Exit on failure
    }

    // Initialize the array
    initializeArray(array, SIZE);

    // Performing the benchmark for computing the sum
    double timeTaken = timeFunction(computeSum, array, SIZE);
    long long sum = computeSum(array, SIZE);
    
    // Compute average, min, and max
    double avg = computeAverage(array, SIZE);
    int max = findMax(array, SIZE);
    int min = findMin(array, SIZE);

    // Print the results
    printResults(sum, avg, max, min, timeTaken);

    free(array);  // Free allocated memory
    return 0;  // All good! 
}