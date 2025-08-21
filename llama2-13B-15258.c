//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ARRAY_SIZE 100
#define MAGIC_NUMBER 42

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[MAX_ARRAY_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_ARRAY_SIZE - 1; i++) {
        for (j = 0; j < MAX_ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void shuffle_array(int arr[MAX_ARRAY_SIZE]) {
    int i, j, random_index;
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        random_index = rand() % MAX_ARRAY_SIZE;
        swap(&arr[i], &arr[random_index]);
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {4, 2, 1, 3, 5, 8, 6};
    int i, j;
    clock_t start, end;

    printf("Before Sorting: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    start = clock();
    bubble_sort(arr);
    end = clock();

    printf("After Sorting: \n");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Time Taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}