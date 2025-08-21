//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void shuffle(int arr[], int n) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        k = arr[j];
        arr[j] = arr[i];
        arr[i] = k;
    }
}

int partition(int arr[], int left, int right) {
    int pivot = arr[left];
    int i = left + 1;
    for (int j = left + 1; j <= right; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[left], arr[i - 1]);
    return i - 1;
}

int main() {
    int arr[10] = {3, 2, 1, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    srand(time(NULL));
    shuffle(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int pivot = MAGIC_NUMBER;
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int partition_result = partition(arr, left, right);
        left = partition_result + 1;
        right = partition_result - 1;
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}