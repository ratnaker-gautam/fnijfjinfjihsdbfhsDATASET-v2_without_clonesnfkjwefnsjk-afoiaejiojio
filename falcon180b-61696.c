//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 10000

int main() {
    int arr[MAX_SIZE];
    int n, i, j, k, count = 0, start, end, step;
    double elapsed_time;
    char input_str[100];

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Fill the array with random integers
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    quicksort(arr, 0, n - 1);
    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}

void quicksort(int arr[], int low, int high) {
    int i = low, j = high, temp;
    int pivot = arr[(low + high) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    /* recursion */
    if (low < j)
        quicksort(arr, low, j);
    if (i < high)
        quicksort(arr, i, high);
}