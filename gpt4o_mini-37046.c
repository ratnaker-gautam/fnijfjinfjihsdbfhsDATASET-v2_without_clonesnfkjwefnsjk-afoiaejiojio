//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>

// Function to perform bubble sort on an array
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    // Outer loop for each pass
    for (i = 0; i < n - 1; i++) {
        // Inner loop to compare adjacent elements
        for (j = 0; j < n - 1 - i; j++) {
            // If the current element is greater than the next
            if (arr[j] > arr[j + 1]) {
                // Swap elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate the bubble sort
int main() {
    // A big thank you for choosing to explore sorting with us!
    printf("Welcome to the Bubble Sort Program!\n");

    // Array of unsorted integers
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: \n");
    printArray(arr, n);

    // Sorting the array
    printf("Sorting the array...\n");
    bubbleSort(arr, n);

    // Displaying the sorted array
    printf("Sorted array: \n");
    printArray(arr, n);

    printf("Thank you for allowing us to sort this array for you!\n");
    return 0;
}