//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void fill_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void quicksort(int *array, int left, int right) {
    if (left >= right) {
        return;
    }

    int pivot = array[(left + right) / 2];
    int index = partition(array, left, right, pivot);

    quicksort(array, left, index - 1);
    quicksort(array, index, right);
}

int partition(int *array, int left, int right, int pivot) {
    while (left <= right) {
        while (array[left] < pivot) {
            left++;
        }
        while (array[right] > pivot) {
            right--;
        }
        if (left <= right) {
            int temp = array[left];
            array[left] = array[right];
            array[right] = temp;
            left++;
            right--;
        }
    }
    return left;
}

void print_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    fill_array(array, ARRAY_SIZE);
    printf("Array filled with random numbers.\n");

    clock_t start = clock();
    quicksort(array, 0, ARRAY_SIZE - 1);
    clock_t end = clock();

    printf("Array sorted using quicksort.\n");
    
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort the array: %f seconds\n", time_taken);

    // Optional: Uncomment to print the sorted array
    // print_array(array, ARRAY_SIZE);
    
    free(array);
    return EXIT_SUCCESS;
}