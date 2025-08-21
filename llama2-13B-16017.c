//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define SORT_MAX 100

// Definition of the compare function
int compare(const void *a, const void *b) {
    int *aa = (int *)a;
    int *bb = (int *)b;

    if (*aa < *bb) {
        return -1;
    } else if (*aa > *bb) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int arr[SORT_MAX] = {42, 13, 21, 7, 3, 1};
    int i, j, min;

    // Print the initial array
    printf("Initial array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using selection sort
    for (i = 0; i < SORT_MAX - 1; i++) {
        min = i;
        for (j = i + 1; j < SORT_MAX; j++) {
            if (compare(arr + min, arr + j) < 0) {
                min = j;
            }
        }
        if (min != i) {
            swap(arr + min, arr + i);
        }
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Definition of the swap function
void swap(void *a, void *b) {
    int *aa = (int *)a;
    int *bb = (int *)b;

    *aa = *bb;
    *bb = *aa;
}