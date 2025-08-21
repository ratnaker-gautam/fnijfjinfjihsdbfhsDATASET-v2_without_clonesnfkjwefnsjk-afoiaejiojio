//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compare two strings for sorting
int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to sort an array of strings
void sortStrings(char *arr[], int n) {
    qsort(arr, n, sizeof(char *), compare);
}

// Function to print the sorted strings
void printStrings(char *arr[], int n) {
    printf("\nSorted Strings:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }
}

// Function to read strings from user
void readStrings(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Enter string %d: ", i + 1);
        arr[i] = (char *)malloc(100 * sizeof(char)); // Allocate memory for each string
        if (arr[i] == NULL) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(EXIT_FAILURE); // Exit if memory allocation fails
        }
        scanf("%99s", arr[i]); // Limiting the input size
    }
}

// Function to free allocated memory for strings
void freeStrings(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        free(arr[i]); // Free each string
    }
}

int main() {
    int n;

    printf("Enter the number of strings you want to sort: ");
    scanf("%d", &n);
    
    // Allocate memory for string pointers
    char **arr = (char **)malloc(n * sizeof(char *));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE; // Exit if memory allocation fails
    }

    // Read strings from user
    readStrings(arr, n);

    // Sort the strings
    sortStrings(arr, n);

    // Print the sorted strings
    printStrings(arr, n);

    // Free allocated memory
    freeStrings(arr, n);
    free(arr); // Free the array of pointers

    return 0; // Exit successfully
}