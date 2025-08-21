//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to search for a number in an array using linear search
int linear_search(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// Function to search for a number in an array using binary search
int binary_search(int arr[], int n, int target) {
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of random numbers
    int arr[100];
    for (int i = 0; i < 100; i++) {
        arr[i] = random_number(1, 100);
    }

    // Print the array
    printf("Array: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Get the target number from the user
    int target;
    printf("Enter the number to search for: ");
    scanf("%d", &target);

    // Search for the number using linear search
    int linear_search_result = linear_search(arr, 100, target);
    if (linear_search_result == -1) {
        printf("Number not found using linear search.\n");
    } else {
        printf("Number found at index %d using linear search.\n", linear_search_result);
    }

    // Search for the number using binary search
    int binary_search_result = binary_search(arr, 100, target);
    if (binary_search_result == -1) {
        printf("Number not found using binary search.\n");
    } else {
        printf("Number found at index %d using binary search.\n", binary_search_result);
    }

    return 0;
}