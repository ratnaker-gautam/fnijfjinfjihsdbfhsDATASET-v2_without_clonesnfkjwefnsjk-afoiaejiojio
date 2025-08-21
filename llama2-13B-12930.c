//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: shocked
////////////////////////////////////////////////////////////////////////////////
// SHOCKING SORTING ALGORITHM THAT WILL BLOW YOUR MIND! //
////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

void sort_array(int arr[], int size);

int main() {
    int arr[MAX_ARRAY_SIZE] = {3, 2, 1, 4, 5, 6, 7, 8};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("BEFORE SORTING: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort_array(arr, size);

    printf("AFTER SORTING: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void sort_array(int arr[], int size) {
    int i, j, temp;

    // SHOCKING SORTING ALGORITHM STARTS HERE! //

    for (i = 0; i < size; i++) {
        for (j = i + 1; j < size; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // SHOCKING SORTING ALGORITHM ENDS HERE! //
}