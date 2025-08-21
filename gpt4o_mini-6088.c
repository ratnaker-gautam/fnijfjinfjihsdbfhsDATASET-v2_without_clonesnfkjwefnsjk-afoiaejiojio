//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 1000
#define SEARCH_ATTEMPTS 10

void generate_random_array(int arr[], int size);
void display_array(int arr[], int size);
int linear_search(int arr[], int size, int key);
int binary_search(int arr[], int size, int key);
void sort_array(int arr[], int size);
void welcome_message();
void execute_search(int arr[], int size, int key, int attempt);

int main() {
    srand(time(NULL));
    
    welcome_message();

    int arr[MAX_ELEMENTS];
    generate_random_array(arr, MAX_ELEMENTS);
    printf("Generated Array:\n");
    display_array(arr, MAX_ELEMENTS);

    for (int i = 0; i < SEARCH_ATTEMPTS; i++) {
        int key = rand() % 100; // Random key between 0 and 99
        execute_search(arr, MAX_ELEMENTS, key, i + 1);
    }

    return 0;
}

void welcome_message() {
    printf("Welcome to the Random Array Search Program!\n");
    printf("This program generates a random array and allows you to search for random keys within that array.\n");
    printf("Let's get started!\n\n");
}

void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void display_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linear_search(int arr[], int size, int key) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i; // Return the index where the key is found
        }
    }
    return -1; // Indicate that the key was not found
}

void sort_array(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binary_search(int arr[], int size, int key) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; // Avoids overflow

        if (arr[mid] == key) {
            return mid; // Key found
        }
        if (arr[mid] < key) {
            left = mid + 1; // Search in the right half
        } else {
            right = mid - 1; // Search in the left half
        }
    }
    return -1; // Key not found
}

void execute_search(int arr[], int size, int key, int attempt) {
    // Trying linear search
    int linear_index = linear_search(arr, size, key);
    if (linear_index != -1) {
        printf("Attempt %d: Found key %d at index %d using Linear Search.\n", attempt, key, linear_index);
    } else {
        printf("Attempt %d: Key %d not found using Linear Search.\n", attempt, key);
    }

    // Sort the array before binary search
    int sorted_arr[MAX_ELEMENTS];
    for (int i = 0; i < size; i++) {
        sorted_arr[i] = arr[i];
    }
    sort_array(sorted_arr, size);

    // Trying binary search
    int binary_index = binary_search(sorted_arr, size, key);
    if (binary_index != -1) {
        printf("Attempt %d: Found key %d at index %d using Binary Search in sorted array.\n", attempt, key, binary_index);
    } else {
        printf("Attempt %d: Key %d not found using Binary Search in sorted array.\n", attempt, key);
    }

    printf("\n");
}