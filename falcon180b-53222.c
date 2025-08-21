//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_VALUE 1000

int main() {
    int i, j, n;
    int arr[MAX_SIZE];
    int buckets[MAX_VALUE];

    // Initialize the buckets
    for (i = 0; i < MAX_VALUE; i++) {
        buckets[i] = 0;
    }

    // Get the size of the array
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Get the elements of the array
    printf("Enter the elements of the array: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Sort the array using bucket sort
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        int bucket_index = rand() % MAX_VALUE;
        buckets[bucket_index]++;
    }

    int index = 0;
    for (i = 0; i < MAX_VALUE; i++) {
        for (j = 0; j < buckets[i]; j++) {
            arr[index++] = i;
        }
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}