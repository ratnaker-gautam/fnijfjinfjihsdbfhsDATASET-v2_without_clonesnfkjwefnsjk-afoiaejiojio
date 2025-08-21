//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Prepare the stage for our heroic ensemble of elements
#define ARRAY_SIZE 1000

// Define the sentinels that guard our array's boundaries
#define NOT_FOUND -1
#define FOUND 1

// Cast our searching algorithm as the protagonist of this grand tale
int binarySearch(int arr[], int target, int low, int high) {
    // Divide and conquer, they say. So let's do just that!
    while (low <= high) {
        // Locate the midpoint, the crossroads of our search
        int mid = (low + high) / 2;

        // Eureka! The target and the midpoint unite in harmony
        if (arr[mid] == target) return FOUND;

        // If we haven't struck gold yet, let's refine our search
        if (arr[mid] < target) {
            low = mid + 1;  // Advance into uncharted territory on the right
        } else {
            high = mid - 1; // Retreat to the undiscovered regions on the left
        }
    }

    // Alas, the target remains elusive. Let's hoist the white flag of surrender
    return NOT_FOUND;
}

int main() {
    // Assemble our array of valiant integers, each standing guard at its post
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i + 1;
    }

    // Enter the valiant knight errant, the target we seek
    int target;
    printf("Enter the target you seek, oh valiant adventurer: ");
    scanf("%d", &target);

    // Unleash the binary search algorithm, our champion of efficiency
    int result = binarySearch(arr, target, 0, ARRAY_SIZE-1);

    // Proclaim the triumph or lament the loss
    if (result == FOUND) {
        printf("Huzzah! The target, a noble integer, has been discovered!\n");
    } else {
        printf("Alas, the target remains hidden, its whereabouts a mystery.\n");
    }

    return 0;
}