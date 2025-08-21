//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

void generateRandomArray(int array[], int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
}

void printArray(int array[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void statisticalSort(int array[], int size) {
    int num_swaps = 0;
    int num_comparisons = 0;

    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (array[i] > array[j]) {
                // Swap elements
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
                num_swaps++;

                // Increment comparisons for the current element
                num_comparisons += j - i;

                // Increment comparisons for the next element
                num_comparisons += i - j - 1;
            }
        }
    }

    // Print statistics
    printf("Array: ");
    printArray(array, size);
    printf("Num Swaps: %d\n", num_swaps);
    printf("Num Comparisons: %d\n", num_comparisons);
}

int main() {
    int array[MAX_SIZE];
    int size = MAX_SIZE;

    srand(time(NULL));

    generateRandomArray(array, size);
    printArray(array, size);

    statisticalSort(array, size);

    return 0;
}