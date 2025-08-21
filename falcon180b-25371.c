//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000000

int generateRandomArray(int arr[], int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE;
    }

    return 0;
}

int compare(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;

    if (x < y) {
        return -1;
    } else if (x > y) {
        return 1;
    } else {
        return 0;
    }
}

void bucketSort(int arr[], int size) {
    int max = arr[0];
    int min = arr[0];

    for (int i = 0; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        } else if (arr[i] < min) {
            min = arr[i];
        }
    }

    int range = max - min + 1;
    int bucketSize = range / size;

    int *buckets[size];

    for (int i = 0; i < size; i++) {
        buckets[i] = malloc(bucketSize * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int k = arr[j] - min;

            if (k >= 0 && k < range) {
                int index = k / bucketSize;

                if (index >= 0 && index < size) {
                    int *ptr = buckets[index];

                    for (int l = 0; l < bucketSize; l++) {
                        if (ptr[l] == 0) {
                            ptr[l] = arr[j];
                            break;
                        }
                    }
                }
            }
        }
    }

    int index = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucketSize; j++) {
            if (buckets[i][j]!= 0) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
}

int main() {
    int arr[MAX_SIZE];

    generateRandomArray(arr, MAX_SIZE);

    printf("Before sorting:\n");

    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    bucketSort(arr, MAX_SIZE);

    printf("After sorting:\n");

    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}