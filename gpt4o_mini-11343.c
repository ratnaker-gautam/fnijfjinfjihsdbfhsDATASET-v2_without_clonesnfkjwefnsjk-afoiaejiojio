//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define where our tale begins
#define MAX_ELEMENTS 100
#define MAX_SIZE 1000

// A haunting character to represent our advanced search
typedef struct {
    int index;
    int value;
} SearchResult;

// Puzzling function to play our game of search
SearchResult binarySearch(int arr[], int left, int right, int x) {
    SearchResult result = {-1, -1}; // Initialize result as not found
    
    // The riddle begins
    while (left <= right) {
        int mid = left + (right - left) / 2; // Split the array down the middle
        if (arr[mid] == x) {
            result.index = mid;  // Magic found!
            result.value = arr[mid];
            return result; // We reveal the answer!
        }
        if (arr[mid] < x) {
            left = mid + 1; // Venture to the right lane
        } else {
            right = mid - 1; // Retreat to the left lane
        }
    }
    return result;  // The secret remains unsolved
}

// Mystic function to concoct a sorted array
void generateSortedArray(int arr[], int size) {
    srand(time(NULL)); // Ensuring randomness from our magical watch
    arr[0] = rand() % 10; // Start with a low number
    for (int i = 1; i < size; i++) {
        arr[i] = arr[i - 1] + (rand() % 10 + 1); // Always ascending
    }
}

// A mystical output function to reveal our findings to the world
void printResult(SearchResult result, int value) {
    if (result.index != -1) {
        printf("Eureka! Element %d found at index %d.\n", value, result.index);
    } else {
        printf("Alas! Element %d not found in the realm of numbers.\n", value);
    }
}

// Let's gather our elements for a grand display
void displayArray(int arr[], int size) {
    printf("Array Elements:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX_ELEMENTS];
    int size = MAX_ELEMENTS; // Maximum storytellers on this quest
    int elementToFind;

    // Forge our magical array
    generateSortedArray(arr, size);

    // Indulge in the wonders of our creation
    displayArray(arr, size);

    // The challenge is proclaimed
    printf("Enter the element you wish to find: ");
    scanf("%d", &elementToFind);

    // Engage in the search duel
    SearchResult result = binarySearch(arr, 0, size - 1, elementToFind);

    // Wrap up this tale with honors or lament
    printResult(result, elementToFind);

    return 0; // Our journey ends here
}