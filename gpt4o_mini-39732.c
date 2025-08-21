//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: energetic
#include <stdio.h>

// Function prototype for binary search
int binarySearch(int arr[], int size, int target);

// Function to print an array for demonstration
void printArray(int arr[], int size) {
    printf("Array: [ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

int main() {
    // A cool set of numbers to search within
    int arr[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Print the initial array to give a nice visual
    printArray(arr, size);
    
    // It's time to hunt for the number, let's get wild!
    int target;
    printf("🎯 Enter the number you want to search for in the array: ");
    scanf("%d", &target);
    printf("\nSearching for %d in the array... Hold tight! 🚀\n\n", target);

    // Perform the binary search
    int result = binarySearch(arr, size, target);

    // Analyze the result of the search
    if (result != -1) {
        printf("🎉 Hooray! %d was found at index %d! 🎉\n", target, result);
    } else {
        printf("😢 Sorry, %d was not found in the array. Better luck next time! 😢\n", target);
    }
    
    // Introduce a looping feature to continue searching
    char choice;
    do {
        printf("\nDo you want to search for another number? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'y' || choice == 'Y') {
            printf("🔥 Let’s do it again! Enter the new number: ");
            scanf("%d", &target);
            result = binarySearch(arr, size, target);
            if (result != -1) {
                printf("🎉 Hooray! %d was found at index %d! 🎉\n", target, result);
            } else {
                printf("😢 Sorry, %d was not found in the array. Better luck next time! 😢\n", target);
            }
        }
    } while (choice == 'y' || choice == 'Y');
    
    printf("\nThanks for playing! 🤘 Have a great day!\n");

    return 0;
}

// Function to perform binary search
int binarySearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    // A loop that keeps the energy high while searching
    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Let’s see if we’ve hit the jackpot
        if (arr[mid] == target) {
            return mid; // Bingo, we've found it!
        }
        // If the target is greater, ignore the left half
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        // If the target is smaller, ignore the right half
        else {
            right = mid - 1;
        }
        // Feedback for each step in our search journey
        printf("🤔 Checking index %d: %d\n", mid, arr[mid]);
    }

    // Target wasn't found, disappointment level rising...
    return -1;
}