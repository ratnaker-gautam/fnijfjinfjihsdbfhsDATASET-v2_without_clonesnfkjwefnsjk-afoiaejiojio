//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void bucket_sort(int arr[], int n) {
    int i, j, index, max = arr[0], min = arr[0];

    /* Find the maximum and minimum values in the array */
    for (i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    /* Calculate the range of the array */
    int range = max - min + 1;

    /* Create an array of empty buckets */
    int buckets[MAX_SIZE];
    for (i = 0; i < MAX_SIZE; i++) {
        buckets[i] = 0;
    }

    /* Place each element into its corresponding bucket */
    for (i = 0; i < n; i++) {
        index = (arr[i] - min) / range;
        buckets[index]++;
    }

    /* Concatenate the elements back into the original array */
    i = 0;
    for (j = 0; j < MAX_SIZE; j++) {
        while (buckets[j] > 0) {
            arr[i] = min + j * range;
            i++;
            buckets[j]--;
        }
    }
}

int main() {
    int arr[] = { 10, 7, 8, 9, 1, 5 };
    int n = sizeof(arr) / sizeof(arr[0]);

    /* Call the bucket_sort function */
    bucket_sort(arr, n);

    /* Print the sorted array */
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}