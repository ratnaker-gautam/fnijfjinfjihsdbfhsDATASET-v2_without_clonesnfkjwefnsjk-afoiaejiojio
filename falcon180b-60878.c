//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000

void randomize(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int *buckets = (int *)malloc(MAX_SIZE * sizeof(int));
    memset(buckets, 0, MAX_SIZE * sizeof(int));

    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / 10;
        buckets[bucketIndex]++;
    }

    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (buckets[i] > 0) {
            for (int j = 0; j < buckets[i]; j++) {
                arr[index++] = i * 10 + (j * 10);
            }
        }
    }
}

int main() {
    int arr[MAX_SIZE];
    int size;

    printf("Enter the size of the array: ");
    scanf("%d", &size);

    randomize(arr, size);
    printArray(arr, size);

    bucketSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}