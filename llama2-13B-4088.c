//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAGIC_NUMBER 0xDEADBEEF

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void shuffle(int *arr, int n) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        k = arr[j];
        arr[j] = arr[i];
        arr[i] = k;
    }
}

int partition(int *arr, int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[low], arr[i - 1]);
    return i - 1;
}

void quicksort(int *arr, int low, int high) {
    if (low < high) {
        int pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

int main() {
    srand(MAGIC_NUMBER);
    int arr[10] = {0};
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
    }
    quicksort(arr, 0, 9);
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}