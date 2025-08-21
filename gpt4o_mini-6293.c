//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define BUFFER_SIZE 1024

void bubbleSort(int arr[], int n);
void printArray(int arr[], int size);
void swap(int *xp, int *yp);

int main() {
    int arr[MAX_SIZE];
    int n, i;
    char buffer[BUFFER_SIZE];

    printf("Welcome to the Mind-Bending Sorting Experience!\n");
    printf("How many numbers would you like to sort (max %d)? ", MAX_SIZE);
    fgets(buffer, BUFFER_SIZE, stdin);
    n = atoi(buffer);

    if (n <= 0 || n > MAX_SIZE) {
        printf("Invalid input, please enter a number between 1 and %d.\n", MAX_SIZE);
        return 1;
    }

    printf("Enter %d integers to sort:\n", n);
    for (i = 0; i < n; i++) {
        printf("Number %d: ", i + 1);
        fgets(buffer, BUFFER_SIZE, stdin);
        arr[i] = atoi(buffer);
    }

    printf("\nYou've entered the following numbers:\n");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("\nAfter sorting using the mind-bending bubble sort algorithm:\n");
    printArray(arr, n);

    printf("\nThank you for taking part in this surreal sorting journey!\n");
    return 0;
}

void bubbleSort(int arr[], int n) {
    int i, j;
    int swapped;

    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break; // No swapping means array is sorted
        }
    }
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}