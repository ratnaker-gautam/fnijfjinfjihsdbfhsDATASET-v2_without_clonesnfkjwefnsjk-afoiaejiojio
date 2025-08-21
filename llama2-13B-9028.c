//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SORT_TYPES 3

// Configuration variables
int sort_type = 1; // 1 for bubble sort, 2 for selection sort, 3 for insertion sort
int array_size = 20;

// Function to print the sorted array
void print_sorted_array(int arr[], int n) {
    int i;
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using the selected sort type
void sort_array(int arr[], int n) {
    switch (sort_type) {
        case 1: // Bubble sort
            bubble_sort(arr, n);
            break;
        case 2: // Selection sort
            selection_sort(arr, n);
            break;
        case 3: // Insertion sort
            insertion_sort(arr, n);
            break;
        default:
            printf("Invalid sort type selected. Exiting...\n");
            return;
    }
}

// Function to perform bubble sort
void bubble_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to perform selection sort
void selection_sort(int arr[], int n) {
    int i, j, min_idx;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(&arr[i], &arr[min_idx]);
    }
}

// Function to perform insertion sort
void insertion_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 1; i < n; i++) {
        temp = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = temp;
    }
}

int main() {
    srand(time(NULL)); // For randomizing the array
    int arr[MAX_ARRAY_SIZE];
    int n = array_size;

    // Initialize the array with random elements
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Display the unsorted array
    printf("Unsorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Prompt the user to select a sort type
    printf("Select a sort type (1 for bubble sort, 2 for selection sort, 3 for insertion sort): ");
    scanf("%d", &sort_type);

    // Sort the array using the selected sort type
    sort_array(arr, n);

    // Display the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}