//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void generate_random_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random number between 0 and 9999
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

void selection_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        swap(&array[i], &array[min_idx]);
    }
}

void insertion_sort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

double benchmark_sort(void (*sort_func)(int *, int), int *array, int size) {
    clock_t start_time = clock();
    sort_func(array, size);
    clock_t end_time = clock();
    return (double)(end_time - start_time) / CLOCKS_PER_SEC;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int array1[ARRAY_SIZE], array2[ARRAY_SIZE], array3[ARRAY_SIZE];

    generate_random_array(array1, ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array2[i] = array1[i];
        array3[i] = array1[i];
    }

    double bubble_time = benchmark_sort(bubble_sort, array1, ARRAY_SIZE);
    double selection_time = benchmark_sort(selection_sort, array2, ARRAY_SIZE);
    double insertion_time = benchmark_sort(insertion_sort, array3, ARRAY_SIZE);

    printf("Benchmark results for sorting algorithms on an array of size %d:\n", ARRAY_SIZE);
    printf("Bubble Sort took: %.6f seconds\n", bubble_time);
    printf("Selection Sort took: %.6f seconds\n", selection_time);
    printf("Insertion Sort took: %.6f seconds\n", insertion_time);

    return 0;
}