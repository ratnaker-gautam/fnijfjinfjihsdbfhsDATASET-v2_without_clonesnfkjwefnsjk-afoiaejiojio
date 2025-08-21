//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main() {
    int arr[] = {1, 5, 8, 2, 9, 3, 6, 4, 7};
    int n = sizeof(arr) / sizeof(int);

    // Let's pretend we're sorting the numbers according to their coolness factor.
    // The coolest number will be at the end, and the least cool at the beginning.

    for (int i = 0; i < n - 1; i++) {
        // Loop through the array and compare each number with its neighbor.
        // If the current number is cooler than its neighbor, swap them.
        if (arr[i] > arr[i + 1]) {
            // Oh look, a cooler number! Let's swap them.
            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;
        }
    }

    // Now, let's show off our super cool sorted array!
    printf("Behold, the coolest numbers, sorted in ascending order of coolness:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // But wait, there's more! Let's do it again, but this time, we'll sort the numbers in descending order of coolness.
    // The coolest number will be at the beginning, and the least cool at the end.

    for (int i = 0; i < n - 1; i++) {
        // Loop through the array and compare each number with its neighbor.
        // If the current number is less cool than its neighbor, swap them.
        if (arr[i] < arr[i + 1]) {
            // Oh no, a less cool number! Let's swap them.
            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;
        }
    }

    // Now, let's show off our super uncool sorted array!
    printf("Behold, the least cool numbers, sorted in descending order of coolness:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // And just for fun, let's do it one more time, but this time, we'll sort the numbers in a completely random order.
    // Who knows what we'll get?

    for (int i = 0; i < n - 1; i++) {
        // Loop through the array and randomly swap two numbers.
        int index1 = rand() % n;
        int index2 = rand() % n;
        int temp = arr[index1];
        arr[index1] = arr[index2];
        arr[index2] = temp;
    }

    // Now, let's show off our super random sorted array!
    printf("Behold, the most random numbers, sorted in a completely random order:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}