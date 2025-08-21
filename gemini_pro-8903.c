//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// A recursive function to compute the factorial of a number
int factorial(int n) {
    if (n == 1) { // Base case: The factorial of 1 is 1
        return 1;
    } else { // Recursive case: Multiply n by the factorial of n-1
        return n * factorial(n - 1);
    }
}

// A recursive function to perform binary search on a sorted array
int binary_search(int arr[], int left, int right, int target) {
    if (left <= right) { // Check if the array is valid
        int mid = (left + right) / 2; // Calculate the midpoint
        if (arr[mid] == target) { // Found the target!
            return mid;
        } else if (arr[mid] < target) { // Target is in the right half
            return binary_search(arr, mid + 1, right, target);
        } else { // Target is in the left half
            return binary_search(arr, left, mid - 1, target);
        }
    }
    return -1; // Target not found
}

// A recursive function to print all subsets of a given set
void print_subsets(int set[], int n, int index) {
    if (index == n) { // Base case: Reached the end of the set
        printf("{ ");
        for (int i = 0; i < n; i++) {
            if (set[i]) {
                printf("%d ", i + 1);
            }
        }
        printf("}\n");
    } else { // Recursive case: Explore both including and excluding the current element
        set[index] = 0; // Exclude the current element
        print_subsets(set, n, index + 1);
        set[index] = 1; // Include the current element
        print_subsets(set, n, index + 1);
    }
}

int main() {
    int choice, num, result;

    printf("Welcome to the C Recursive Adventure!\n");
    printf("Choose an option:\n");
    printf("1. Compute the factorial\n");
    printf("2. Perform binary search\n");
    printf("3. Print all subsets\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter a number to compute its factorial: ");
            scanf("%d", &num);
            result = factorial(num);
            printf("The factorial of %d is: %d\n", num, result);
            break;
        case 2:
            // Initialize a sorted array for binary search
            int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
            int target;
            printf("Enter the target value to search for: ");
            scanf("%d", &target);
            result = binary_search(arr, 0, 9, target);
            if (result == -1) {
                printf("Target not found in the array.\n");
            } else {
                printf("Target found at index: %d\n", result);
            }
            break;
        case 3:
            // Initialize a set for subset generation
            int set[] = {0, 0, 0, 0, 0};
            int set_size = sizeof(set) / sizeof(int);
            printf("The subsets of the given set are:\n");
            print_subsets(set, set_size, 0);
            break;
        case 4:
            printf("Exiting the C Recursive Adventure.\n");
            break;
        default:
            printf("Invalid choice. Please choose a valid option.\n");
    }

    return 0;
}