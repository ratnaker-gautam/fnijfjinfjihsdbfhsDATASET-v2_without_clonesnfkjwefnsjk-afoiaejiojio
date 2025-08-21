//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Function to compare two integers for qsort
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// Helper function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to demonstrate sorting
int main() {
    // Greeting the user
    printf("Welcome to the Array Sorting Program!\n");
    printf("We are grateful for your interest in learning C programming!\n");

    // Define an array and its size
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Display the unsorted array
    printf("Unsorted array: \n");
    printArray(arr, n);

    // Sort the array using qsort
    printf("Sorting the array using the qsort function...\n");
    qsort(arr, n, sizeof(int), compare);

    // Display the sorted array
    printf("Sorted array: \n");
    printArray(arr, n);

    // We can also add more diverse arrays to explore sorting
    int arr2[] = {5, 3, 8, 1, 2, 7, 6, 4};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);

    printf("Another unsorted array: \n");
    printArray(arr2, n2);

    // Sorting the second array
    printf("Sorting the second array...\n");
    qsort(arr2, n2, sizeof(int), compare);
    
    printf("Sorted second array: \n");
    printArray(arr2, n2);

    // demonstrate a custom sorting method
    int arr3[] = {12, 11, 13, 5, 6};
    int n3 = sizeof(arr3) / sizeof(arr3[0]);

    printf("Custom array before sorting: \n");
    printArray(arr3, n3);

    // Implementing a simple selection sort on custom array
    for (int i = 0; i < n3 - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n3; j++) {
            if (arr3[j] < arr3[min_idx]) {
                min_idx = j;
            }
        }
        
        // Swap the found minimum element with the first element
        int temp = arr3[min_idx];
        arr3[min_idx] = arr3[i];
        arr3[i] = temp;
    }

    // Display the array after selection sort
    printf("Custom array after selection sort: \n");
    printArray(arr3, n3);

    // Conclusion statement
    printf("Thank you for engaging with this sorting example! We hope you learned a lot today.\n");
    printf("Happy coding!\n");

    return 0;
}