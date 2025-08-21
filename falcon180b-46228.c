//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

void bucket_sort(int arr[], int size);

int main() {
    srand(time(NULL));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Before Sorting:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    bucket_sort(arr, SIZE);
    printf("After Sorting:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}

void bucket_sort(int arr[], int size) {
    int max = arr[0], min = arr[0];
    for (int i = 0; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    int range = max - min;
    int bucket_size = range / size;
    int *bucket[size];
    for (int i = 0; i < size; i++) {
        bucket[i] = (int *) malloc(bucket_size * sizeof(int));
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            bucket[i][j] = 0;
        }
    }
    for (int i = 0; i < size; i++) {
        int index = (arr[i] - min) / bucket_size;
        bucket[index][(arr[i] - min) % bucket_size]++;
    }
    int k = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            for (int l = 0; l < bucket[i][j]; l++) {
                arr[k++] = min + j * bucket_size + l;
            }
        }
    }
}