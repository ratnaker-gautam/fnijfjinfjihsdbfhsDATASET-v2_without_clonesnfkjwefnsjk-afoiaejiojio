//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to find the minimum value in an array
int findMin(int arr[], int n) {
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int max = findMin(arr, n);
    int numBuckets = max / 10 + 1;
    int* buckets[numBuckets];
    for (int i = 0; i < numBuckets; i++) {
        buckets[i] = (int*)malloc(sizeof(int) * n);
    }

    // Place elements in appropriate buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / 10;
        buckets[bucketIndex][i] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < numBuckets; i++) {
        insertionSort(buckets[i], n);
    }

    // Merge the sorted buckets
    int j = 0;
    for (int i = 0; i < numBuckets; i++) {
        for (int k = 0; k < n; k++) {
            arr[j++] = buckets[i][k];
        }
    }
}

// Function to perform insertion sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter the elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}