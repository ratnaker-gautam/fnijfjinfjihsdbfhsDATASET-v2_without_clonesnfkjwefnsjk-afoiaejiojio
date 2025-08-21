//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define SEARCH_KEY 42

void fill_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void display_array(const int arr[], int size) {
    printf("Array elements:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linear_search(const int arr[], int size, int key) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i; // Found the key
        }
    }
    return -1; // Key not found
}

int binary_search(const int arr[], int size, int key) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == key) {
            return mid; // Found the key
        } else if (arr[mid] < key) {
            left = mid + 1; // Move to the right half
        } else {
            right = mid - 1; // Move to the left half
        }
    }
    return -1; // Key not found
}

void sort_array(int arr[], int size) {
    // Simple Bubble Sort for demonstration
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

int main() {
    srand(time(0)); // Seeding the random number generator

    // Create an array
    int arr[SIZE];
    fill_array(arr, SIZE);
    display_array(arr, SIZE);

    // Perform Linear Search
    printf("Searching for key %d using Linear Search...\n", SEARCH_KEY);
    int linear_result = linear_search(arr, SIZE, SEARCH_KEY);
    
    if (linear_result != -1) {
        printf("Key %d found at index %d using Linear Search.\n", SEARCH_KEY, linear_result);
    } else {
        printf("Key %d not found using Linear Search.\n", SEARCH_KEY);
    }

    // Sort array for Binary Search
    sort_array(arr, SIZE);
    printf("Array sorted for Binary Search.\n");
    display_array(arr, SIZE);

    // Perform Binary Search
    printf("Searching for key %d using Binary Search...\n", SEARCH_KEY);
    int binary_result = binary_search(arr, SIZE, SEARCH_KEY);
    
    if (binary_result != -1) {
        printf("Key %d found at index %d using Binary Search.\n", SEARCH_KEY, binary_result);
    } else {
        printf("Key %d not found using Binary Search.\n", SEARCH_KEY);
    }

    return 0;
}