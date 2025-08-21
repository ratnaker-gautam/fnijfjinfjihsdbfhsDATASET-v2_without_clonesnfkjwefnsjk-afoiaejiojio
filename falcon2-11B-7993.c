//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to find the maximum value in an array
int max(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the median of two sorted arrays
double median(int arr1[], int size1, int arr2[], int size2) {
    int n1 = size1;
    int n2 = size2;
    int i, j, k;
    int arr[n1 + n2];

    for (i = 0; i < n1; i++) {
        arr[i] = arr1[i];
    }

    for (j = 0; j < n2; j++) {
        arr[n1 + j] = arr2[j];
    }

    if (n1 > n2) {
        for (k = 0; k < n2; k++) {
            arr[n1 + k] = arr[n1 + k + 1];
        }
        n1 += n2;
    }

    int mid = n1 / 2;

    if (n1 % 2 == 0) {
        return (arr[mid - 1] + arr[mid]) / 2;
    } else {
        return arr[mid];
    }
}

int main() {
    int arr1[] = {2, 3, 4, 5, 6};
    int arr2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size1 = sizeof(arr1) / sizeof(arr1[0]);
    int size2 = sizeof(arr2) / sizeof(arr2[0]);

    printf("Maximum value in array 1: %d\n", max(arr1, size1));
    printf("Maximum value in array 2: %d\n", max(arr2, size2));

    printf("Median of two sorted arrays: %.2f\n", median(arr1, size1, arr2, size2));

    return 0;
}