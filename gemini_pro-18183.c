//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: beginner-friendly
#include <stdio.h>

// Calculate the factorial of a number using recursion
int factorial(int n) {
    if (n > 0) {
        // Recursively calculate the factorial of n-1
        return n * factorial(n - 1);
    } else {
        // Base case: factorial of 0 is defined to be 1
        return 1;
    }
}

// Print a pyramid of numbers of height n using recursion
void print_pyramid(int n) {
    if (n > 0) {
        // Recursively print the pyramid of height n-1
        print_pyramid(n - 1);

        // Print a line of numbers from 1 to n
        for (int i = 1; i <= n; i++) {
            printf("%d ", i);
        }
        // Move to the next line
        printf("\n");
    }
}

// Perform binary search on a sorted array to find the index of a given element
int binary_search(int arr[], int low, int high, int element) {
    if (low <= high) {
        // Calculate the mid point of the current search range
        int mid = (low + high) / 2;

        // Check if the element is at the mid point
        if (arr[mid] == element) {
            return mid;
        } else if (arr[mid] < element) {
            // Recursively search the right half of the current range
            return binary_search(arr, mid + 1, high, element);
        } else {
            // Recursively search the left half of the current range
            return binary_search(arr, low, mid - 1, element);
        }
    } else {
        // Element not found
        return -1;
    }
}

int main() {
    // Example 1: Calculate the factorial of a number
    int factorial_result = factorial(5);
    printf("Factorial of 5: %d\n", factorial_result);

    // Example 2: Print a pyramid of numbers
    print_pyramid(4);

    // Example 3: Perform binary search on a sorted array
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15};
    int search_result = binary_search(arr, 0, 7, 11);
    if (search_result != -1) {
        printf("Element found at index %d\n", search_result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}