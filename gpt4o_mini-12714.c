//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1024
#define NUM_TRIALS 1000000

void generateData(int *data, int size) {
    for (int i = 0; i < size; ++i) {
        data[i] = rand() % 100; // Random integers between 0 and 99
    }
}

void sortArray(int *arr, int size) {
    // Simple bubble sort for learning purposes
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

void searchElement(int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            printf("Element %d found at index %d.\n", target, i);
            return;
        }
    }
    printf("Element %d not found.\n", target);
}

void performanceTesting() {
    int *data = (int *)malloc(MAX_SIZE * sizeof(int));
    if (!data) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    generateData(data, MAX_SIZE);

    clock_t start, end;

    // Sorting performance
    start = clock();
    sortArray(data, MAX_SIZE);
    end = clock();
    double sortTime = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sorting %d elements took %.6f seconds.\n", MAX_SIZE, sortTime);

    // Searching performance
    int target = data[MAX_SIZE - 1]; // Searching for the largest element
    start = clock();
    searchElement(data, MAX_SIZE, target);
    end = clock();
    double searchTime = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Searching for %d took %.6f seconds.\n", target, searchTime);

    free(data);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Performance Testing of Sorting and Searching Algorithms\n");
    performanceTesting();

    return 0;
}