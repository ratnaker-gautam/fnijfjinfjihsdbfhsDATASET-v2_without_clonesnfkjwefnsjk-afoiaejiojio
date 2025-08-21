//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 20

void generate_sorted_array(int* array, int size) {
    srand(time(NULL));
    array[0] = rand() % 10; // Start with a small positive number
    
    // Generate sorted array with random unique elements
    for (int i = 1; i < size; i++) {
        int next_value;
        do {
            next_value = array[i - 1] + (rand() % 10) + 1;  // Ensure sorted uniqueness
        } while (next_value <= array[i - 1]);
        
        array[i] = next_value;
    }
}

int binary_search(int* array, int size, int target) {
    int left = 0;
    int right = size - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (array[mid] == target) {
            return mid;  // Target found
        } else if (array[mid] < target) {
            left = mid + 1;  // Search the right half
        } else {
            right = mid - 1; // Search the left half
        }
    }
    
    return -1;  // Target not found
}

void display_array(int* array, int size) {
    printf("Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    printf("************************************\n");
    printf("*      Retro Binary Search Tool    *\n");
    printf("************************************\n");
    
    int array[ARRAY_SIZE];
    generate_sorted_array(array, ARRAY_SIZE);
    display_array(array, ARRAY_SIZE);
    
    int target;
    printf("Enter the number you want to search for: ");
    scanf("%d", &target);

    int result = binary_search(array, ARRAY_SIZE, target);
    
    if (result != -1) {
        printf("Number %d found at index %d.\n", target, result);
    } else {
        printf("Sorry, number %d is not in the array.\n", target);
    }

    printf("************************************\n");
    return 0;
}