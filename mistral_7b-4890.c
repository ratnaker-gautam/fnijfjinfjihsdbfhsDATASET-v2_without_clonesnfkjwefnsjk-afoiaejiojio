//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 100

typedef struct {
    int capacity;
    int *array;
} Bucket;

void bucketSort(int arr[], int n) {
    int i, bucketNum, index;
    Bucket *arrBuckets;

    bucketNum = pow(2, ceil(log2(n)));
    arrBuckets = (Bucket *)malloc(bucketNum * sizeof(Bucket));

    for(i = 0; i < bucketNum; i++) {
        arrBuckets[i].capacity = n / bucketNum;
        arrBuckets[i].array = (int *)calloc(arrBuckets[i].capacity, sizeof(int));
    }

    for(i = 0; i < n; i++) {
        index = (arr[i] % bucketNum) * (arrBuckets[0].capacity / bucketNum);
        arrBuckets[index].array[arrBuckets[index].capacity++] = arr[i];
    }

    for(i = 0; i < bucketNum; i++) {
        int j, temp;
        for(j = 0; j < arrBuckets[i].capacity - 1; j++) {
            if(arrBuckets[i].array[j] > arrBuckets[i].array[j+1]) {
                temp = arrBuckets[i].array[j];
                arrBuckets[i].array[j] = arrBuckets[i].array[j+1];
                arrBuckets[i].array[j+1] = temp;
            }
        }
    }

    i = 0;
    for(bucketNum = 0; bucketNum < n; bucketNum++) {
        for(index = 0; index < arrBuckets[bucketNum % bucketNum].capacity; index++) {
            arr[i++] = arrBuckets[bucketNum % bucketNum].array[index];
        }
    }

    for(i = 0; i < bucketNum; i++) {
        free(arrBuckets[i].array);
    }
    free(arrBuckets);
}

void printArray(int arr[], int size) {
    int i;
    for(i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: \n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}