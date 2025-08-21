//Falcon-180B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000 // maximum size of array

int main(void) {
    int arr[MAX_SIZE]; // declare array of integers
    int size; // declare variable for array size
    int i; // declare variable for loop counter

    // generate random array of integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100; // generate random integer between 0 and 99
    }

    // get array size from user
    printf("Enter array size (up to %d): ", MAX_SIZE);
    scanf("%d", &size);

    // sort array using quicksort algorithm
    quicksort(arr, 0, size - 1);

    // print sorted array
    printf("Sorted array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// quicksort function
void quicksort(int arr[], int low, int high) {
    int i = low, j = high;
    int temp;
    int pivot = arr[(low + high) / 2];

    // partition
    while (i <= j) {
        while (arr[i] > pivot) {
            i++;
        }
        while (arr[j] < pivot) {
            j--;
        }
        if (i <= j) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // recursion
    if (low < j) {
        quicksort(arr, low, j);
    }
    if (i < high) {
        quicksort(arr, i, high);
    }
}