//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

void bucket_sort(int arr[], int n) {
    int i, j, k;
    int *bucket[MAX_RANGE];

    // Initialize all buckets to NULL
    for (i = 0; i < MAX_RANGE; i++) {
        bucket[i] = NULL;
    }

    // Calculate the range of the array
    int range = arr[n - 1] - arr[0] + 1;

    // Calculate the size of each bucket
    int bucket_size = range / n;

    // Distribute the elements into the appropriate buckets
    for (i = 0; i < n; i++) {
        j = arr[i] / bucket_size;
        if (bucket[j] == NULL) {
            bucket[j] = (int *) malloc(sizeof(int) * n);
        }
        k = bucket[j] - arr[i] % bucket_size;
        bucket[j][k] = arr[i];
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < MAX_RANGE; i++) {
        if (bucket[i]!= NULL) {
            insertion_sort(bucket[i], n);
        }
    }

    // Merge the sorted buckets back into the original array
    i = 0;
    for (j = 0; j < MAX_RANGE; j++) {
        if (bucket[j]!= NULL) {
            for (k = 0; k < n; k++) {
                arr[i++] = bucket[j][k];
            }
            free(bucket[j]);
            bucket[j] = NULL;
        }
    }
}

void insertion_sort(int arr[], int n) {
    int i, j;
    int temp;

    for (i = 1; i < n; i++) {
        temp = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = temp;
    }
}

int main() {
    int i, n;
    int arr[MAX_SIZE];

    // Read the size of the array from the user
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Read the elements of the array from the user
    printf("Enter the elements of the array:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Sort the array using bucket sort
    bucket_sort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}