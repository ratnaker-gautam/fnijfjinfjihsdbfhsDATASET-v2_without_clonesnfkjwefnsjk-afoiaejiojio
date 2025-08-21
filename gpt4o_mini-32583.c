//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000
#define SEARCH_ITEM 666 // Let's search for the infamous number 666!

void generate_random_array(int arr[], int size) {
    srand(time(NULL)); // Seed for randomness
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX; // Fill the array with random numbers
    }
}

void bubble_sort(int arr[], int size) {
    // A whimsical bubble sort
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap the numbers
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binary_search(int arr[], int size, int item) {
    // The magical binary search
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == item)
            return mid; // Found the item!
        if (arr[mid] < item)
            left = mid + 1; // Shift left
        else
            right = mid - 1; // Shift right
    }
    return -1; // Not found
}

void print_array(int arr[], int size) {
    printf("Array: [ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

int main() {
    int size = 20; // A significantly small array, for demonstration's sake
    int arr[size];
    
    // A curious introduction
    printf("Welcome to the whimsical land of searching algorithms!\n");
    printf("Today, we are on a quest to find the number %d in a mystical array of numbers.\n", SEARCH_ITEM);
    
    // Generate a random array
    generate_random_array(arr, size);
    
    // Show the array
    print_array(arr, size);
    
    // Sorting the array first – not magical but necessary
    bubble_sort(arr, size);
    printf("After sorting, our trusted array looks like this:\n");
    print_array(arr, size);
    
    // Execute the binary search
    printf("Time to search for the number %d...\n\n", SEARCH_ITEM);
    int result = binary_search(arr, size, SEARCH_ITEM);
    
    // Reveal the results of the search
    if (result != -1) {
        printf("Eureka! The number %d is found at index %d.\n", SEARCH_ITEM, result);
    } else {
        printf("Alas! The number %d is not found in our enchanted array.\n", SEARCH_ITEM);
    }
    
    // Grand finale
    printf("Thank you for joining us on this delightful journey of searching algorithms!\n");
    printf("May your coding adventures be ever wondrous!\n");
    
    return 0;
}