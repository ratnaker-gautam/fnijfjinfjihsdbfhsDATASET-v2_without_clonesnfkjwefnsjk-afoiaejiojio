//Falcon-180B DATASET v1.0 Category: Recursive ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Recursive function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0 || n == 1)
        return 1;
    else
        return n * factorial(n - 1);
}

// Function to calculate the permutations of an array
int permutations(int arr[], int size, int k) {
    int i, j, temp;
    int count = 0;

    // Iterate through the array and swap elements
    for (i = 0; i < size; i++) {
        for (j = i + 1; j < size; j++) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;

            // Recursively calculate the permutations of the remaining elements
            count += permutations(arr, size - 1, k - 1);

            // Swap back the elements to their original positions
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Calculate the permutations of the remaining elements
    count += permutations(arr, size - 1, k - 1);

    return count;
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    int k = 3;

    // Calculate the permutations of the array
    int count = permutations(arr, size, k);

    // Print the original array
    printf("Original array: ");
    printArray(arr, size);

    // Print the permutations of the array
    printf("Permutations of the array: ");
    for (int i = 0; i < count; i++) {
        printArray(arr, size);
    }

    return 0;
}