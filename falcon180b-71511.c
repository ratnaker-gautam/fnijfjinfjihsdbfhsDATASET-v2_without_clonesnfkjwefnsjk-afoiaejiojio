//Falcon-180B DATASET v1.0 Category: Sorting ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int n, i, j, temp;
    int choice;
    float avg;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate random numbers for the array
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print the unsorted array
    printf("Unsorted Array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Ask the user which sorting algorithm they want to use
    printf("Enter 1 for Bubble Sort\n");
    printf("Enter 2 for Selection Sort\n");
    printf("Enter 3 for Insertion Sort\n");
    scanf("%d", &choice);

    // Sort the array using the chosen algorithm
    switch (choice) {
        case 1:
            bubbleSort(arr, MAX_SIZE);
            break;
        case 2:
            selectionSort(arr, MAX_SIZE);
            break;
        case 3:
            insertionSort(arr, MAX_SIZE);
            break;
        default:
            printf("Invalid choice!\n");
            return 0;
    }

    // Print the sorted array
    printf("Sorted Array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the average of the sorted array
    avg = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        avg += arr[i];
    }
    avg /= MAX_SIZE;

    // Print the average
    printf("Average: %.2f\n", avg);

    return 0;
}

// Bubble Sort algorithm
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Selection Sort algorithm
void selectionSort(int arr[], int n) {
    int i, j, minIndex, temp;
    for (i = 0; i < n - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// Insertion Sort algorithm
void insertionSort(int arr[], int n) {
    int i, j, temp;
    for (i = 1; i < n; i++) {
        temp = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
}