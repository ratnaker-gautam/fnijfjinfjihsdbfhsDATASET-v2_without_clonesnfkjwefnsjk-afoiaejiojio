//Falcon-180B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int partition(int arr[], int low, int high) {
    int pivot = rand_int(low, high);
    int temp = arr[pivot];
    arr[pivot] = arr[high];
    arr[high] = temp;

    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX_SIZE];
    int size = rand_int(1, MAX_SIZE);

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, 1000);
    }

    printf("Before sorting:\n");
    print_array(arr, size);

    quick_sort(arr, 0, size - 1);

    printf("After sorting:\n");
    print_array(arr, size);

    return 0;
}