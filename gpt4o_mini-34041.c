//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 100
#define SORT_METHODS 3

// Function prototypes
void bubbleSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void selectionSort(int arr[], int n);
void generateRandomArray(int arr[], int n);
void printArray(int arr[], int n);
void displayMenu();
void executeSort(int choice, int arr[], int n);

// Main function
int main() {
    int arr[MAX_ELEMENTS];
    int n = MAX_ELEMENTS;
    int choice;

    // Seed the random number generator
    srand(time(0));

    // Generate a random array
    generateRandomArray(arr, n);

    // Display menu and execute chosen sort
    do {
        displayMenu();
        printf("Enter your choice (1-%d), or 0 to exit: ", SORT_METHODS);
        scanf("%d", &choice);
        if(choice > 0 && choice <= SORT_METHODS) {
            printf("Array before sorting: \n");
            printArray(arr, n);
            executeSort(choice, arr, n);
            printf("Array after sorting: \n");
            printArray(arr, n);
        } else if(choice != 0) {
            printf("Invalid choice, please try again.\n");
        }
    } while(choice != 0);

    return 0;
}

// Generate a random array of integers
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;  // Random numbers between 0 and 999
    }
}

// Print array
void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Display sorting menu
void displayMenu() {
    printf("Choose a sorting method:\n");
    printf("1. Bubble Sort\n");
    printf("2. Quick Sort\n");
    printf("3. Selection Sort\n");
}

// Execute the chosen sort on the array
void executeSort(int choice, int arr[], int n) {
    // Create a temporary copy of the original array to sort
    int temp[MAX_ELEMENTS];
    for(int i = 0; i < n; i++) {
        temp[i] = arr[i];
    }

    switch(choice) {
        case 1:
            bubbleSort(temp, n);
            break;
        case 2:
            quickSort(temp, 0, n-1);
            break;
        case 3:
            selectionSort(temp, n);
            break;
        default:
            break;
    }

    // Copy sorted array back to original
    for(int i = 0; i < n; i++) {
        arr[i] = temp[i];
    }
}

// Bubble sort algorithm
void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Quick sort algorithm
void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Partition function for quick sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for(int j = low; j <= high - 1; j++) {
        if(arr[j] < pivot) {
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    // Swap arr[i + 1] and arr[high] (or pivot)
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

// Selection sort algorithm
void selectionSort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        int min_idx = i;
        for(int j = i+1; j < n; j++) {
            if(arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}