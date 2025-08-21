//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 50

void printArray(int arr[], int size) {
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
    int temp;
    printf("Bubble Sort: The slothful sorter is ready to bring you joy!\n");
    
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0; // We'll check if any swaps happened
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap the two elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1; // We made a swap!
            }
        }
        printf("After pass %d, the array is ", i + 1);
        printArray(arr, size);
        if (!swapped) break; // If no swaps happened, array is already sorted
    }
    printf("Bubble Sort: Success! Like a sloth climbing a tree, we have achieved greatness!\n");
}

void selectionSort(int arr[], int size) {
    int minIndex, temp;
    printf("Selection Sort: The picky chooser is here!\n");
    
    for (int i = 0; i < size - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j; // Find the smallest element
            }
        }
        // Swap the found min element with the first element
        temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;

        printf("After selecting element %d, the array is ", i + 1);
        printArray(arr, size);
    }
    printf("Selection Sort: We have selected a marvelously organized array!\n");
}

void insertionSort(int arr[], int size) {
    int key, j;
    printf("Insertion Sort: Time to place the cards in order, one by one!\n");
    
    for (int i = 1; i < size; i++) {
        key = arr[i];
        j = i - 1;

        // Move elements greater than key to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
        
        printf("After inserting %d, the array is ", key);
        printArray(arr, size);
    }
    printf("Insertion Sort: All cards are in a perfect order! Hooray!\n");
}

int main() {
    int arr[MAX_ELEMENTS];
    srand(time(0));

    // Fill the array with random integers
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }

    printf("Initial random array:\n");
    printArray(arr, MAX_ELEMENTS);

    // Perform Bubble Sort
    int bubbleArr[MAX_ELEMENTS];
    for(int i = 0; i < MAX_ELEMENTS; i++) { bubbleArr[i] = arr[i]; } // Copy array
    bubbleSort(bubbleArr, MAX_ELEMENTS);

    // Perform Selection Sort
    int selectionArr[MAX_ELEMENTS];
    for(int i = 0; i < MAX_ELEMENTS; i++) { selectionArr[i] = arr[i]; } // Copy array
    selectionSort(selectionArr, MAX_ELEMENTS);

    // Perform Insertion Sort
    int insertionArr[MAX_ELEMENTS];
    for(int i = 0; i < MAX_ELEMENTS; i++) { insertionArr[i] = arr[i]; } // Copy array
    insertionSort(insertionArr, MAX_ELEMENTS);

    printf("Final sorted array using Bubble Sort:\n");
    printArray(bubbleArr, MAX_ELEMENTS);
    
    printf("Final sorted array using Selection Sort:\n");
    printArray(selectionArr, MAX_ELEMENTS);
    
    printf("Final sorted array using Insertion Sort:\n");
    printArray(insertionArr, MAX_ELEMENTS);

    printf("All sorts complete! Let’s go celebrate with a non-existent array party!\n");

    return 0;
}