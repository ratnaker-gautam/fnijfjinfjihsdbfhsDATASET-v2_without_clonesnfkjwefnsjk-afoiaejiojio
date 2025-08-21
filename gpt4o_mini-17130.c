//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAY_SIZE 10
#define MAX_INT 100

// Function prototypes
void generateRandomNumbers(int *array, int size);
void printArray(const char *title, int *array, int size);
int calculateSum(int *array, int size);
double calculateAverage(int *array, int size);
int findMax(int *array, int size);
int findMin(int *array, int size);
void sortArray(int *array, int size);
void swap(int *a, int *b);
void performComplexOperations(int *array, int size);

int main() {
    int numbers[ARRAY_SIZE];
    
    // Initialize random seed
    srand((unsigned int)time(NULL));

    // Generate random numbers in the array
    generateRandomNumbers(numbers, ARRAY_SIZE);

    // Print the randomly generated array
    printArray("Random Numbers", numbers, ARRAY_SIZE);

    // Compute and print the sum of the array
    int sum = calculateSum(numbers, ARRAY_SIZE);
    printf("Sum: %d\n", sum);

    // Compute and print the average of the array
    double avg = calculateAverage(numbers, ARRAY_SIZE);
    printf("Average: %.2f\n", avg);

    // Find and print the maximum value in the array
    int max = findMax(numbers, ARRAY_SIZE);
    printf("Maximum Value: %d\n", max);

    // Find and print the minimum value in the array
    int min = findMin(numbers, ARRAY_SIZE);
    printf("Minimum Value: %d\n", min);

    // Sort the array and print the sorted array
    sortArray(numbers, ARRAY_SIZE);
    printArray("Sorted Numbers", numbers, ARRAY_SIZE);

    // Perform more complex operations on the array
    performComplexOperations(numbers, ARRAY_SIZE);
    
    return 0;
}

// Function definitions

void generateRandomNumbers(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_INT;
    }
}

void printArray(const char *title, int *array, int size) {
    printf("%s:\n", title);
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int calculateSum(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

double calculateAverage(int *array, int size) {
    if (size == 0) return 0;
    return (double)calculateSum(array, size) / size;
}

int findMax(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int findMin(int *array, int size) {
    int min = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

void sortArray(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void performComplexOperations(int *array, int size) {
    int sum = calculateSum(array, size);
    printf("Performing complex operations...\n");
    printf("Sum of array elements: %d\n", sum);

    // Calculate square of each element and print
    printf("Squares of each element:\n");
    for (int i = 0; i < size; i++) {
        printf("%d^2 = %d\n", array[i], array[i] * array[i]);
    }

    // Calculate and print factorial of each element
    printf("Factorials of each element:\n");
    for (int i = 0; i < size; i++) {
        long long factorial = 1;
        for (int j = 1; j <= array[i]; j++) {
            factorial *= j;
        }
        printf("%d! = %lld\n", array[i], factorial);
    }

    // Check for prime numbers
    printf("Prime numbers in the array:\n");
    for (int i = 0; i < size; i++) {
        bool isPrime = true;
        if (array[i] <= 1) isPrime = false;
        for (int j = 2; j * j <= array[i]; j++) {
            if (array[i] % j == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) {
            printf("%d ", array[i]);
        }
    }
    printf("\n");
}