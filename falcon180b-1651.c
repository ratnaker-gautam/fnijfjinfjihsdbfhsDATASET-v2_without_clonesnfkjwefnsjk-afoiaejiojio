//Falcon-180B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int arr[SIZE];
    int i;

    // fill the array with random integers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000000;
    }

    // print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // sort the array using merge sort
    mergeSort(arr, 0, SIZE-1);

    // print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// merge sort function
void mergeSort(int arr[], int left, int right) {
    int mid;
    int i, j, k;
    int temp[SIZE];

    // base case
    if (left >= right) {
        return;
    }

    // find the middle point
    mid = left + (right - left) / 2;

    // divide the array into two halves
    for (i = left; i <= mid; i++) {
        temp[i] = arr[i];
    }
    for (j = mid + 1; j <= right; j++) {
        temp[j] = arr[j];
    }

    // merge the two halves
    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (temp[i] <= temp[j]) {
            arr[k] = temp[i];
            i++;
        } else {
            arr[k] = temp[j];
            j++;
        }
        k++;
    }

    // copy the remaining elements of left half
    while (i <= mid) {
        arr[k] = temp[i];
        i++;
        k++;
    }

    // copy the remaining elements of right half
    while (j <= right) {
        arr[k] = temp[j];
        j++;
        k++;
    }

    // recursively sort the left and right halves
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
}