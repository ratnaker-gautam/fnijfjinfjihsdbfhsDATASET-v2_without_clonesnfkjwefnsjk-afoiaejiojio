//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

struct node {
    int data;
    int index;
};

void swap(struct node *a, struct node *b) {
    struct node temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int n) {
    struct node bucket[MAX_SIZE];
    int i, j, k, max, min;
    for (i = 0; i < n; i++) {
        bucket[arr[i] / 10].index = i;
    }
    for (i = 0; i < MAX_SIZE; i++) {
        if (bucket[i].index!= -1) {
            for (j = i + 1; j < MAX_SIZE; j++) {
                if (bucket[j].index!= -1 && bucket[j].data < bucket[i].data) {
                    swap(&bucket[i], &bucket[j]);
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        arr[i] = bucket[arr[i] / 10].data;
    }
}

void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Unsorted array: ");
    printArray(arr, n);
    bucketSort(arr, n);
    printf("Sorted array: ");
    printArray(arr, n);
    return 0;
}