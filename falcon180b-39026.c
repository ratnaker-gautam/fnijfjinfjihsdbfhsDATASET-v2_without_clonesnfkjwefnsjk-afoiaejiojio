//Falcon-180B DATASET v1.0 Category: Memory management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_ALLOC 10
#define MIN_ALLOC 1

int main() {
    int i, j;
    int *arr;
    int size = MAX_SIZE;
    int num_allocs = 0;
    int min_alloc = MIN_ALLOC;
    int max_alloc = MAX_ALLOC;
    int alloc_size = rand() % (max_alloc - min_alloc + 1) + min_alloc;
    srand(time(NULL));

    arr = (int *)malloc(size * sizeof(int));

    if (arr == NULL) {
        printf("Memory allocation failed\n");
        return 0;
    }

    for (i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Initial array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < num_allocs; i++) {
        j = rand() % size;
        if (j > 0 && j < size - 1) {
            alloc_size = rand() % (max_alloc - min_alloc + 1) + min_alloc;
            if (j + alloc_size > size - 1) {
                alloc_size = size - j - 1;
            }
            for (int k = j; k < j + alloc_size; k++) {
                arr[k] = rand() % 1000;
            }
        }
    }

    printf("Modified array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);

    return 0;
}