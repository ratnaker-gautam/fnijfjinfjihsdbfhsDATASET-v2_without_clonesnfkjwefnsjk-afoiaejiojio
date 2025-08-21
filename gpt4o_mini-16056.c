//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void printMenu();
void printArray(int* arr, int size);
void bubbleSort(int* arr, int size);
void selectionSort(int* arr, int size);
void insertionSort(int* arr, int size);
void generateRandomArray(int* arr, int size, int range);

int main() {
    int size = 10; // Size of the array
    int range = 100; // Range of random numbers
    int choice;

    // Dynamic memory allocation for array
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    // Generate initial random array
    generateRandomArray(arr, size, range);
    printf("Initial Random Array:\n");
    printArray(arr, size);

    do {
        printMenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Sorted Array using Bubble Sort:\n");
                bubbleSort(arr, size);
                printArray(arr, size);
                break;
            case 2:
                printf("Sorted Array using Selection Sort:\n");
                selectionSort(arr, size);
                printArray(arr, size);
                break;
            case 3:
                printf("Sorted Array using Insertion Sort:\n");
                insertionSort(arr, size);
                printArray(arr, size);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 0);

    // Free dynamically allocated memory
    free(arr);
    return EXIT_SUCCESS;
}

void printMenu() {
    printf("\nSorting Menu:\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

void generateRandomArray(int* arr, int size, int range) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % range;
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        // Swap
        int temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

void insertionSort(int* arr, int size) {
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