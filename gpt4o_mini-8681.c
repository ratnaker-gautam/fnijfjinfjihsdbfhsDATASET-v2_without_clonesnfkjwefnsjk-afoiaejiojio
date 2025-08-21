//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 20

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
        // After each pass, the largest element bubbles up like a joyful bubble in a fizzy drink.
        printf("Pass %d: ", i + 1);
        printArray(arr, size);
    }
}

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers from 0 to 99.
    }
}

void initializeRandomSeed() {
    srand(time(NULL)); // Seeding the random number generator with current time.
}

int main() {
    int arr[ARRAY_SIZE];
    initializeRandomSeed(); // Let the randomness commence!

    generateRandomArray(arr, ARRAY_SIZE);
    printf("Original Array: ");
    printArray(arr, ARRAY_SIZE);

    printf("Sorting Journey Begins...\n");
    bubbleSort(arr, ARRAY_SIZE); // Embrace the chaotic beauty of sorting.

    printf("Sorted Array: ");
    printArray(arr, ARRAY_SIZE); // The tranquility after the storm.
    
    return 0; // The peaceful conclusion of an adventurous tale.
}