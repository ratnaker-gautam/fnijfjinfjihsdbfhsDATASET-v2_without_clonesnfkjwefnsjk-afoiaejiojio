//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void sortStrings(char *arr[], int n);
void printStrings(char *arr[], int n);
void investigateSorting(char *arr[], int n);

// Main function
int main() {
    printf("Elementary, my dear Watson! We are about to sort these mysterious words.\n");

    char *words[] = {"cab", "apple", "zebra", "banana", "ape", "kiwi", "orange", "grape"};
    int n = sizeof(words) / sizeof(words[0]);

    printf("Original Array:\n");
    printStrings(words, n);

    investigateSorting(words, n);

    return 0;
}

// Function to sort an array of strings
void sortStrings(char *arr[], int n) {
    char *temp;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (strcmp(arr[j], arr[j+1]) > 0) {
                // Swap the strings
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to print an array of strings
void printStrings(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");
}

// Function to investigate and sort the strings
void investigateSorting(char *arr[], int n) {
    printf("Let us conduct a thorough investigation...\n");

    sortStrings(arr, n);

    printf("Sorted Array:\n");
    printStrings(arr, n);

    printf("The case is closed, Watson. The words have been sorted with precision!\n");
}