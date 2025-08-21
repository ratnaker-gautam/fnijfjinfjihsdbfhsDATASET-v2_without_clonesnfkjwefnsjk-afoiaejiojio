//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 100
#define MAX_ELEMENTS 1000

void bucket_sort(int array[], int n) {
    int i, j, index;
    int buckets[MAX_BUCKETS];

    // Initialize all buckets to empty
    for (i = 0; i < MAX_BUCKETS; i++) {
        buckets[i] = -1;
    }

    // Place each element into its corresponding bucket
    for (i = 0; i < n; i++) {
        index = array[i] * MAX_BUCKETS / (MAX_ELEMENTS - 1);
        if (buckets[index] == -1) {
            buckets[index] = i;
        } else {
            j = buckets[index];
            while (j >= 0) {
                j--;
            }
            buckets[index] = j;
            buckets[j] = i;
        }
    }

    // Concatenate the sorted buckets back into the original array
    i = 0;
    for (j = 0; j < MAX_BUCKETS; j++) {
        if (buckets[j]!= -1) {
            array[i++] = array[buckets[j]];
        }
    }
}

int main() {
    int array[MAX_ELEMENTS];
    int n, i;

    // Fill the array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = rand() % MAX_ELEMENTS;
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using bucket sort
    n = MAX_ELEMENTS;
    bucket_sort(array, n);

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}