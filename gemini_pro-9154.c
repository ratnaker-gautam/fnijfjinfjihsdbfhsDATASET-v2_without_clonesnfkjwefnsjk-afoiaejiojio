//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// DONALD KNUTH'S MIXED-RADIX SORTING ALGORITHM

// Type definitions
typedef unsigned long int MIXED_DIGIT;
typedef unsigned long int MIXED_NUMBER;

// Radix and digit size constants
#define RADIX                 10
#define DIGIT_SIZE            1

// Function to swap two mixed numbers
void swap(MIXED_NUMBER *a, MIXED_NUMBER *b) {
    MIXED_NUMBER temp = *a;
    *a = *b;
    *b = temp;
}

// Function to count the number of digits in a mixed number
int countDigits(MIXED_NUMBER number) {
    int count = 0;
    while (number > 0) {
        number /= RADIX;
        count++;
    }
    return count;
}

// Function to get the digit at a given position in a mixed number
MIXED_DIGIT getDigit(MIXED_NUMBER number, int position) {
    return (number / ((MIXED_NUMBER)RADIX << (position * DIGIT_SIZE))) % RADIX;
}

// Function to sort an array of mixed numbers using mixed-radix sorting
void mixedRadixSort(MIXED_NUMBER *array, int size) {
    // Find the maximum number to determine the maximum number of digits
    MIXED_NUMBER maxNumber = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > maxNumber) {
            maxNumber = array[i];
        }
    }

    // Count the number of digits in the maximum number
    int maxDigits = countDigits(maxNumber);

    // Create an array of buckets to store numbers in each digit position
    MIXED_NUMBER buckets[RADIX][size];

    // Iterate over each digit position
    for (int position = 0; position < maxDigits; position++) {
        // Distribute numbers into the buckets based on their digit at the current position
        int bucketIndices[RADIX] = {0};
        for (int i = 0; i < size; i++) {
            MIXED_DIGIT digit = getDigit(array[i], position);
            buckets[digit][bucketIndices[digit]++] = array[i];
        }

        // Combine the numbers from the buckets back into the array
        int index = 0;
        for (int i = 0; i < RADIX; i++) {
            for (int j = 0; j < bucketIndices[i]; j++) {
                array[index++] = buckets[i][j];
            }
        }
    }
}

// Main function
int main() {
    // Generate a random array of mixed numbers
    MIXED_NUMBER array[] = {123, 456, 789, 101112, 131415, 161718, 192021, 222324, 252627, 282930};
    const int size = sizeof(array) / sizeof(array[0]);

    // Sort the array using mixed-radix sorting
    mixedRadixSort(array, size);

    // Print the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%lu ", array[i]);
    }
    printf("\n");

    return 0;
}