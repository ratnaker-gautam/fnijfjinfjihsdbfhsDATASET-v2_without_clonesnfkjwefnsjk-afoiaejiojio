//Falcon-180B DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int i, j, temp, n;
    clock_t start, end;
    double cpu_time_used;

    // Generate random array
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    // Sort the array using Merge Sort
    start = clock();
    merge_sort(arr, 0, MAX_SIZE - 1);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Time taken: %lf seconds\n", cpu_time_used);

    return 0;
}

void merge_sort(int arr[], int left, int right) {
    int i, j, k;
    int n1, n2;

    // Divide the array into two parts
    n1 = (right - left) / 2;
    n2 = n1 + 1;

    // Merge the two parts
    merge_sort(arr, left, n1);
    merge_sort(arr, n1 + 1, right);

    // Merge the two sorted parts
    i = left;
    j = n1 + 1;
    k = left;

    while (i <= n1 && j <= right) {
        if (arr[i] < arr[j]) {
            arr[k] = arr[i];
            i++;
        } else {
            arr[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= n1) {
        arr[k] = arr[i];
        i++;
        k++;
    }

    while (j <= right) {
        arr[k] = arr[j];
        j++;
        k++;
    }
}