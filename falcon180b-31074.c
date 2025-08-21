//Falcon-180B DATASET v1.0 Category: Sorting ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100000

int main() {
    int arr[SIZE];
    int i;
    srand(time(NULL));

    // populate array with random numbers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // sort array using cocktail sort
    for (i = 0; i < SIZE - 1; i++) {
        int swapped = 0;
        int start = 0;
        int end = SIZE - i - 1;

        while (start < end) {
            if (arr[start] > arr[end]) {
                int temp = arr[start];
                arr[start] = arr[end];
                arr[end] = temp;
                swapped = 1;
            }
            start++;
            end--;
        }

        // if no swaps were made, array is sorted
        if (!swapped) {
            break;
        }

        // reverse array to complete cocktail sort
        for (int j = 0; j < end - start + 1; j++) {
            int temp = arr[start + j];
            arr[start + j] = arr[end - j];
            arr[end - j] = temp;
        }
    }

    // print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}