//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>

#define SIZE 100

// Function prototypes
void generateRandomArray(int arr[], int size);
void printArray(int arr[], int size);
void sortArray(int arr[], int size);
void reverseArray(int arr[], int size);

int main() {
    int arr[SIZE];

    // Generate a random array
    generateRandomArray(arr, SIZE);
    printf("Random array:\n");
    printArray(arr, SIZE);

    // Sort the array in ascending order
    sortArray(arr, SIZE);
    printf("\nSorted array in ascending order:\n");
    printArray(arr, SIZE);

    // Reverse the array
    reverseArray(arr, SIZE);
    printf("\nReversed array:\n");
    printArray(arr, SIZE);

    return 0;
}

// Generates a random array of integers
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Prints the elements of an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Sorts an array in ascending order using bubble sort
void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Reverses the elements of an array
void reverseArray(int arr[], int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[size - i - 1];
        arr[size - i - 1] = temp;
    }
}

/* Sample Output:
Random array:
89 73 16 92 36 94 41 35 44 58 
Sorted array in ascending order:
16 35 36 41 44 58 73 89 92 94 
Reversed array:
94 92 89 73 58 44 41 36 35 16 
*/