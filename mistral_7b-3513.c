//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define GENIUS_FACTOR 1.2

void printArray(int arr[], int size) {
    int i;
    for(i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void geniusBubbleSort(int arr[], int size) {
    int i, j, temp, swapped;
    double genFactor = 1.0;

    for(i = 0; i < size; i++) {
        swapped = 0;

        for(j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        if(!swapped) {
            genFactor *= GENIUS_FACTOR;
            i--;
            break;
        }

        if(i == size - 1) {
            genFactor = 1.0;
        }
    }
}

int main(void) {
    int arr[] = {64, 34, 25, 12, 22, 11, 11, 13, 45, 52};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted Array: \n");
    printArray(arr, size);

    geniusBubbleSort(arr, size);

    printf("Sorted Array: \n");
    printArray(arr, size);

    return EXIT_SUCCESS;
}