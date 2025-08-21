//Falcon-180B DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

void paranoid_swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void paranoid_bubble_sort(int arr[], int n) {
    int i, j, swapped;
    do {
        swapped = 0;
        for (i = 0; i < n - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                paranoid_swap(&arr[i], &arr[i + 1]);
                swapped = 1;
            }
        }
    } while (swapped);
}

int main() {
    int arr[MAX_SIZE];
    int n;

    // Generate random array
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array
    paranoid_bubble_sort(arr, MAX_SIZE);

    // Print sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}