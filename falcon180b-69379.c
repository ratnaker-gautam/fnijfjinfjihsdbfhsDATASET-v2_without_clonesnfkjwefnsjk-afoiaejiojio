//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

void bucket_sort(int *arr, int size) {
    int i, j, k, temp;
    int *bucket[10];
    for (i = 0; i < 10; i++) {
        bucket[i] = (int *) malloc(sizeof(int) * size);
    }
    for (i = 0; i < size; i++) {
        k = arr[i] / 10;
        bucket[k] = (int *) realloc(bucket[k], sizeof(int) * (size + 1));
        bucket[k][size] = arr[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < size; j++) {
            arr[j] = bucket[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        free(bucket[i]);
    }
}

void generate_array(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int arr[SIZE], i;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Before Sorting:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    bucket_sort(arr, SIZE);
    printf("After Sorting:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}