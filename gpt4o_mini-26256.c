//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printArray(int arr[], int n) {
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int n) {
    printf("Starting Bubble Sort! Brace yourselves...\n");
    
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                printf("Swapping %d and %d!\n", arr[j], arr[j+1]);
            } else {
                printf("No swap needed for %d and %d.\n", arr[j], arr[j+1]);
            }
        }
    }
    printf("Bubble sort completed, what a roller-coaster ride!\n");
}

void selectionSort(int arr[], int n) {
    printf("Selection Sort in action! Can you feel the tension?\n");
    
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        printf("Looking for the smallest element from index %d...\n", i);
        
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
                printf("Found a new minimum at index %d (%d)!\n", min_idx, arr[min_idx]);
            }
        }
        // Swap the found minimum element with the first element
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            printf("Swapping %d with %d!\n", arr[i], arr[min_idx]);
        } else {
            printf("No swap needed for index %d!\n", i);
        }
    }
    printf("Selection sort completed, what a thrilling experience!\n");
}

void insertionSort(int arr[], int n) {
    printf("Here comes Insertion Sort! Get ready to dive in!\n");
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        printf("Inserting key %d...\n", key);
        
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            printf("Shifting %d to the right!\n", arr[j]);
            j--;
        }
        arr[j + 1] = key;
        printf("Inserted %d at index %d!\n", key, j + 1);
    }
    printf("Insertion sort finished! What a journey!\n");
}

int main() {
    int arr[SIZE];
    srand(time(0));

    printf("Generating an array of size %d with random values!\n", SIZE);
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
    
    printf("Initial array:\n");
    printArray(arr, SIZE);

    // Bubble Sort
    int bubbleArr[SIZE];
    for (int i = 0; i < SIZE; i++) bubbleArr[i] = arr[i];

    bubbleSort(bubbleArr, SIZE);
    printArray(bubbleArr, SIZE);

    // Selection Sort
    int selectionArr[SIZE];
    for (int i = 0; i < SIZE; i++) selectionArr[i] = arr[i];

    selectionSort(selectionArr, SIZE);
    printArray(selectionArr, SIZE);

    // Insertion Sort
    int insertionArr[SIZE];
    for (int i = 0; i < SIZE; i++) insertionArr[i] = arr[i];

    insertionSort(insertionArr, SIZE);
    printArray(insertionArr, SIZE);

    printf("All sorting operations completed successfully! What an exhilarating day!\n");

    return 0;
}