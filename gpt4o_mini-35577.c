//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;  // Random numbers from 0 to 999
    }
}

void display_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int linear_search(int *array, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (array[i] == target) {
            return i; // Element found
        }
    }
    return -1; // Element not found
}

int binary_search(int *array, int size, int target) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (array[mid] == target) {
            return mid; // Element found
        } else if (array[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1; // Element not found
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap array[j] and array[j + 1]
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void benchmark_search(int *array, int size, int target) {
    clock_t start, end;
    
    start = clock();
    int result = linear_search(array, size, target);
    end = clock();
    printf("Linear Search: Element %d found at index %d. Time taken: %lf seconds\n", 
           target, result, ((double)(end - start)) / CLOCKS_PER_SEC);

    start = clock();
    result = binary_search(array, size, target);
    end = clock();
    printf("Binary Search: Element %d found at index %d. Time taken: %lf seconds\n", 
           target, result, ((double)(end - start)) / CLOCKS_PER_SEC);
}

int main() {
    int *array = (int *)malloc(SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL));
    initialize_array(array, SIZE);
    
    printf("Initialized Array:\n");
    display_array(array, SIZE);
    
    int target_value = array[rand() % SIZE];  // Pick a random target from the array
    printf("Searching for the target value: %d\n", target_value);
    
    benchmark_search(array, SIZE, target_value);
    
    bubble_sort(array, SIZE);
    printf("Sorted Array:\n");
    display_array(array, SIZE);
    
    free(array);
    return 0;
}