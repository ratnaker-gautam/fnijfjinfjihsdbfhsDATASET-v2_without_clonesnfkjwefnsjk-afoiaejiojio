//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define THANK_YOU "Thank you for using this program!";

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high;

    while (i <= j) {
        if (arr[i] <= pivot) {
            swap(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    if (i <= j) {
        swap(&arr[i], &arr[low]);
        i++;
    }

    sort(arr, low, i - 1);
    sort(arr, i + 1, high);
}

int main() {
    int arr[MAX_LENGTH] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int i, j, low, high;

    printf("Before sorting: \n");
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    low = 0;
    high = MAX_LENGTH - 1;

    while (low < high) {
        sort(arr, low, high);
        low++;
        high--;
    }

    printf("After sorting: \n");
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}