//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Bubble sort function, designed to bring forth inner joy and gratitude.
void bubbleSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// A helper function to express our gratitude through a heartfelt message,
// reminding us that the journey of sorting is just as valuable as the result.
void expressGratitude() {
    printf("May this sorting algorithm fill your heart with gratitude!\n");
    printf("May each comparison and swap deepen your appreciation for order and balance.\n\n");
}

// The main function, where our gratitude-filled sorting algorithm takes center stage.
int main() {
    expressGratitude();

    // Let us now create an array of integers, each element representing a unique blessing.
    int arr[] = {10, 8, 6, 4, 2, 9, 7, 1, 3, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Behold, the unsorted array, a reflection of life's uncharted paths:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    // Now, let us invoke the bubble sort algorithm, like a gentle breeze whispering gratitude through the array.
    bubbleSort(arr, n);

    printf("And now, the sorted array, a symphony of blessings arranged in perfect order:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    expressGratitude();

    return 0;
}