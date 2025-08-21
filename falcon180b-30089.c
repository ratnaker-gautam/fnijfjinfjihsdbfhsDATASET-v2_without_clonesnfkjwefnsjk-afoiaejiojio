//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define RANGE 1000

int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void bucketSort(int array[], int size) {
    int i, j, max = array[0], min = array[0], range, bucket[SIZE], count[SIZE] = {0};

    // Find the maximum and minimum values in the array
    for (i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
        if (array[i] < min) {
            min = array[i];
        }
    }

    // Calculate the range of the array
    range = max - min + 1;

    // Create an empty bucket array and initialize all elements to zero
    for (i = 0; i < SIZE; i++) {
        bucket[i] = 0;
    }

    // Place each element of the array into the appropriate bucket
    for (i = 0; i < size; i++) {
        bucket[array[i] - min]++;
    }

    // Modify the array by cumulatively summing the counts in the bucket array
    for (i = 1; i < SIZE; i++) {
        count[i] = count[i - 1] + bucket[i - 1];
    }

    // Place each element of the array back into its sorted position
    for (i = size - 1; i >= 0; i--) {
        array[count[array[i] - min] - 1] = array[i];
        count[array[i] - min]--;
    }
}

int main() {
    int i, array[SIZE];
    srand(time(NULL));

    // Generate random numbers and store them in the array
    for (i = 0; i < SIZE; i++) {
        array[i] = generateRandomNumber(0, RANGE);
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using bucket sort
    bucketSort(array, SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}