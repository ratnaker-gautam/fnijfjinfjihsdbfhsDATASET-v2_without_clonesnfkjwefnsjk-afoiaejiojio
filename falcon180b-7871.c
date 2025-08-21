//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Function to initialize the array with random numbers
void initialize(int arr[SIZE]) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to display the array
void display(int arr[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to sort the array in ascending order
void sort(int arr[SIZE]) {
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arr[SIZE];

    // Initialize the array with random numbers
    initialize(arr);

    // Display the unsorted array
    printf("Unsorted array:\n");
    display(arr);

    // Sort the array
    sort(arr);

    // Display the sorted array
    printf("Sorted array:\n");
    display(arr);

    return 0;
}