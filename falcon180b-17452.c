//Falcon-180B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int i, j, n, temp;
    clock_t start, end;
    double cpu_time_used;

    // Initialize the array with random values
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    start = clock();

    // Sort the array using Merge Sort
    mergeSort(arr, 0, n - 1);

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nCPU time used: %lf seconds\n", cpu_time_used);

    return 0;
}

// Merge Sort function
void mergeSort(int arr[], int left, int right) {
    int mid;

    if (left < right) {
        mid = left + (right - left) / 2;

        // Sort the left half
        mergeSort(arr, left, mid);

        // Sort the right half
        mergeSort(arr, mid + 1, right);

        // Merge the sorted halves
        merge(arr, left, mid, right);
    }
}

// Merge function
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1, n2;
    int temp[MAX_SIZE];

    // Find the sizes of the two halves
    n1 = mid - left + 1;
    n2 = right - mid;

    // Copy the two halves into temporary arrays
    for (i = 0; i < n1; i++) {
        temp[i] = arr[left + i];
    }

    for (i = 0; i < n2; i++) {
        temp[n1 + i] = arr[mid + 1 + i];
    }

    // Merge the two halves back into the original array
    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (temp[i] <= temp[j]) {
            arr[k] = temp[i];
            i++;
        } else {
            arr[k] = temp[j];
            j++;
        }
        k++;
    }

    // Copy any remaining elements from the left half
    while (i < n1) {
        arr[k] = temp[i];
        i++;
        k++;
    }

    // Copy any remaining elements from the right half
    while (j < n2) {
        arr[k] = temp[j];
        j++;
        k++;
    }
}