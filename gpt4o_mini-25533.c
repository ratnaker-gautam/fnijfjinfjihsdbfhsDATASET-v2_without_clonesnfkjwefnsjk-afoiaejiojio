//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void printArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);
void insertionSort(int arr[], int size);
void swap(int* a, int* b);

int main() {
    // Let's cheerfully announce the beginning of our sorting adventure!
    printf("🎉 Welcome to the Ultimate Sorting Showcase! 🎉\n");

    // Generate a random number of elements between 5 and 15
    srand(time(0));
    int size = rand() % 11 + 5; // Random size from 5 to 15
    int arr[size];

    // Fill the array with random numbers
    printf("Generating %d random numbers...\n", size);
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }

    // Let's see our unsorted array!
    printf("📊 Unsorted Array: ");
    printArray(arr, size);

    // We’ll cheerfully sort using different sorting algorithms
    printf("\n✨ Let's start sorting with Bubble Sort! ✨\n");
    int bubbleArr[size]; // Create a copy for Bubble Sort
    for (int i = 0; i < size; i++) {
        bubbleArr[i] = arr[i];
    }
    bubbleSort(bubbleArr, size);
    printf("🚀 Bubble Sorted Array: ");
    printArray(bubbleArr, size);

    printf("\n✨ Now, let's have fun with Selection Sort! ✨\n");
    int selectionArr[size]; // Create a copy for Selection Sort
    for (int i = 0; i < size; i++) {
        selectionArr[i] = arr[i];
    }
    selectionSort(selectionArr, size);
    printf("🚀 Selection Sorted Array: ");
    printArray(selectionArr, size);

    printf("\n✨ Finally, let's take a ride with Insertion Sort! ✨\n");
    int insertionArr[size]; // Create a copy for Insertion Sort
    for (int i = 0; i < size; i++) {
        insertionArr[i] = arr[i];
    }
    insertionSort(insertionArr, size);
    printf("🚀 Insertion Sorted Array: ");
    printArray(insertionArr, size);

    // Ending our sorting adventure
    printf("\n🎊 Thank you for joining the sorting fun! 🎊\n");
    return 0;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        int minIndex = i;
        for (int j = i+1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[i], &arr[minIndex]);
    }
}

void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}