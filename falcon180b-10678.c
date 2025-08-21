//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: energetic
#include<stdio.h>
#include<stdlib.h>

#define SIZE 10

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int size) {
    int i;
    for (i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low-1;
    for (int j=low; j<high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i+1], &arr[high]);
    return i+1;
}

void bucketSort(int arr[], int size) {
    int i;
    int *bucket[SIZE];
    for (i=0; i<SIZE; i++) {
        bucket[i] = (int *) malloc(size * sizeof(int));
    }
    for (i=0; i<size; i++) {
        int index = arr[i] / SIZE;
        int j;
        for (j=0; j<index; j++) {
            bucket[j] = (int *) realloc(bucket[j], (j+1) * sizeof(int));
        }
        bucket[index] = (int *) realloc(bucket[index], (j+2) * sizeof(int));
        bucket[index][j] = arr[i];
    }
    for (i=0; i<size; i++) {
        int index = arr[i] / SIZE;
        int j;
        for (j=0; j<index; j++) {
            if (bucket[j][j] > arr[i]) {
                swap(&bucket[j][j], &bucket[j][j+1]);
            }
        }
        swap(&bucket[index][j], &bucket[index][j+1]);
    }
    for (i=0; i<size; i++) {
        int index = arr[i] / SIZE;
        int j;
        for (j=0; j<index; j++) {
            arr[i] = bucket[j][j];
            j++;
        }
    }
    for (i=0; i<SIZE; i++) {
        free(bucket[i]);
    }
}

int main() {
    int arr[] = {7, 3, 1, 8, 2, 6, 5, 4, 9, 0};
    int size = sizeof(arr) / sizeof(arr[0]);
    printArray(arr, size);
    bucketSort(arr, size);
    printArray(arr, size);
    return 0;
}