//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ARRAY_SIZE 1000000
#define MAX_NUM 100

void initialize_array(int* arr, int size);
void print_array(int* arr, int size);
void quicksort(int* arr, int left, int right);
int partition(int* arr, int left, int right);
void swap(int* a, int* b);

int main() {
    srand(time(NULL));
    int* arr = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (!arr) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    initialize_array(arr, ARRAY_SIZE);
    
    printf("Initial array:\n");
    print_array(arr, 10); // Print first 10 elements for brevity

    clock_t start = clock();
    quicksort(arr, 0, ARRAY_SIZE - 1);
    clock_t end = clock();

    printf("\nSorted array:\n");
    print_array(arr, 10); // Print first 10 sorted elements for brevity
    printf("\nSorting time: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    free(arr);
    return EXIT_SUCCESS;
}

void initialize_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform quicksort
void quicksort(int* arr, int left, int right) {
    if (left < right) {
        int pivot_index = partition(arr, left, right);
        quicksort(arr, left, pivot_index - 1);
        quicksort(arr, pivot_index + 1, right);
    }
}

int partition(int* arr, int left, int right) {
    int pivot = arr[right];
    int i = left - 1;
    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[right]);
    return i + 1;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}