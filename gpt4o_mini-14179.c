//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function prototypes
void generateRandomNumbers(int arr[], int size);
void printArray(int arr[], int size);
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);
void insertionSort(int arr[], int size);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void swap(int* a, int* b);

const char* sortAlgorithmNames[] = {
    "Bubble Sort",
    "Selection Sort",
    "Insertion Sort",
    "Quick Sort"
};

void generateRandomNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random number between 0 and 999
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[minIndex], &arr[i]);
    }
}

void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // pivot
    int i = (low - 1); // Index of smaller element
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++; // Increment index of smaller element
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void chooseSortAlgorithm(int arr[], int size) {
    printf("Choose a sorting algorithm:\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("4. Quick Sort\n");
    int choice;
    scanf("%d", &choice);
    
    printf("Original Array:\n");
    printArray(arr, size);
    
    switch (choice) {
        case 1:
            bubbleSort(arr, size);
            printf("Sorted using %s:\n", sortAlgorithmNames[0]);
            break;
        case 2:
            selectionSort(arr, size);
            printf("Sorted using %s:\n", sortAlgorithmNames[1]);
            break;
        case 3:
            insertionSort(arr, size);
            printf("Sorted using %s:\n", sortAlgorithmNames[2]);
            break;
        case 4:
            quickSort(arr, 0, size - 1);
            printf("Sorted using %s:\n", sortAlgorithmNames[3]);
            break;
        default:
            printf("Invalid choice!\n");
            return;
    }
    printArray(arr, size);
}

int main() {
    int arr[MAX_SIZE];
    srand(time(NULL)); // Seed for randomness
    
    generateRandomNumbers(arr, MAX_SIZE);
    
    chooseSortAlgorithm(arr, MAX_SIZE);
    
    return 0;
}