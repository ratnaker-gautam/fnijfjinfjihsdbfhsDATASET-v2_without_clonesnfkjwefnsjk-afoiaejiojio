//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define SORT_MAX 100

// Definition of the comparison function
int compare(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int main() {
    int arr[SORT_MAX] = {42, 13, 21, 7, 3, 11, 17, 23, 41, 19};
    int i, j, temp;

    // Print the initial array
    printf("Initial array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using selection sort
    for (i = 0; i < SORT_MAX - 1; i++) {
        int min = i;
        for (j = i + 1; j < SORT_MAX; j++) {
            if (compare(arr + min, arr + j) > 0) {
                min = j;
            }
        }
        temp = arr[min];
        arr[min] = arr[i];
        arr[i] = temp;
        printf("After %dth iteration: ", i + 1);
        for (j = 0; j < SORT_MAX; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n");
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < SORT_MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}