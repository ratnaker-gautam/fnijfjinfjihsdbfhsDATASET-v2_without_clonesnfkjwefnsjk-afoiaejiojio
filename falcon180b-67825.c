//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000 // size of the array
#define RANGE 1000000 // range of the array

int arr[SIZE]; // array to be sorted
int buckets[RANGE]; // array of buckets

/* Function to generate random numbers between 0 and RANGE */
void generateArray() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % RANGE;
    }
}

/* Function to perform bucket sort */
void bucketSort() {
    int max = arr[0];
    int min = arr[0];

    /* Find the minimum and maximum elements in the array */
    for (int i = 1; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    /* Calculate the range of the array */
    int range = max - min + 1;

    /* Calculate the size of each bucket */
    int bucketSize = range / RANGE;

    /* Initialize the buckets to 0 */
    for (int i = 0; i < RANGE; i++) {
        buckets[i] = 0;
    }

    /* Count the number of elements in each bucket */
    for (int i = 0; i < SIZE; i++) {
        int bucketIndex = (arr[i] - min) / bucketSize;
        buckets[bucketIndex]++;
    }

    /* Calculate the position of each element in the sorted array */
    int position = 0;
    for (int i = 0; i < RANGE; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            int bucketIndex = position + i * bucketSize;
            arr[bucketIndex] = min + i * bucketSize;
            position++;
        }
    }
}

/* Function to print the sorted array */
void printArray() {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    generateArray();
    bucketSort();
    printArray();
    return 0;
}