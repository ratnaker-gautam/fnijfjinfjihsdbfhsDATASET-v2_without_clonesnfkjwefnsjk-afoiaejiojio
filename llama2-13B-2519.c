//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

void sort_array(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low >= high) {
        return; // no need to sort, array is already sorted
    }
    // select a random pivot element
    int pivot = arr[mid];
    int i = low + 1;
    int j = high;

    // partition the array around the pivot
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] >= pivot) {
            j--;
        }
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // recurse on left and right sides
    sort_array(arr, low, i - 1);
    sort_array(arr, j + 1, high);
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int i;
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    sort_array(arr, 0, MAX_ARRAY_SIZE - 1);
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}