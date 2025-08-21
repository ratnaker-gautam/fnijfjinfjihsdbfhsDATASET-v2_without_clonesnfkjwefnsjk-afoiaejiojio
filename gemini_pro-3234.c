//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of 100 random numbers
    int arr[100];
    for (int i = 0; i < 100; i++) {
        arr[i] = rand() % 100;
    }

    // Print the array
    printf("Original array:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    // Sort the array using the bubble sort algorithm
    for (int i = 0; i < 100 - 1; i++) {
        for (int j = 0; j < 100 - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    // Get the number to search for
    int num;
    printf("Enter the number to search for: ");
    scanf("%d", &num);

    // Search for the number using the binary search algorithm
    int left = 0, right = 99, mid;
    while (left <= right) {
        mid = (left + right) / 2;

        if (arr[mid] == num) {
            printf("The number %d was found at index %d.\n", num, mid);
            return 0;
        } else if (arr[mid] < num) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    // If the number was not found, print an error message
    printf("The number %d was not found.\n", num);

    return 0;
}