//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ARRAY_SIZE 100
#define MAX_RANDOM_VALUE 1000

// Function prototypes
void generate_random_numbers(int arr[], int size);
void print_array(int arr[], int size);
bool linear_search(int arr[], int size, int target);
bool binary_search(int arr[], int size, int target);
void sort_array(int arr[], int size);
void swap(int *a, int *b);

int main() {
    int arr[ARRAY_SIZE];
    int target, choice;
    bool found;

    // Seed the random number generator
    srand(time(NULL));

    // Generate random numbers within the defined range
    generate_random_numbers(arr, ARRAY_SIZE);

    printf("Generated Array:\n");
    print_array(arr, ARRAY_SIZE);

    // Prompt user for the target number
    printf("Enter the number you want to search for: ");
    scanf("%d", &target);

    printf("Choose search method:\n1. Linear Search\n2. Binary Search (requires sorted array)\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            found = linear_search(arr, ARRAY_SIZE, target);
            if (found) {
                printf("Number %d found using Linear Search.\n", target);
            } else {
                printf("Number %d not found using Linear Search.\n", target);
            }
            break;
        case 2:
            // Sort the array for binary search
            sort_array(arr, ARRAY_SIZE);
            printf("Sorted Array for Binary Search:\n");
            print_array(arr, ARRAY_SIZE);

            found = binary_search(arr, ARRAY_SIZE, target);
            if (found) {
                printf("Number %d found using Binary Search.\n", target);
            } else {
                printf("Number %d not found using Binary Search.\n", target);
            }
            break;
        default:
            printf("Invalid choice, please select 1 or 2.\n");
            break;
    }

    return 0;
}

// Function to generate random numbers and fill the array
void generate_random_numbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_RANDOM_VALUE;
    }
}

// Function to print the array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Linear search function
bool linear_search(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return true;
        }
    }
    return false;
}

// Binary search function
bool binary_search(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return true;
        }

        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return false;
}

// Function to sort the array using Bubble Sort
void sort_array(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}