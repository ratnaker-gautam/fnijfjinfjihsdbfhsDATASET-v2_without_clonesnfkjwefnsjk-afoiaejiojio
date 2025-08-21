//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100  // The maximal size of the array

// Function to compare two strings
int compareStrings(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to find the position of a string in an array of strings
int findString(const char *target, const char *array[], int size) {
    // Binary search algorithm
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        int result = strcmp(target, array[mid]);
        if (result == 0) {
            return mid;
        } else if (result < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return -1;  // The string was not found
}

int main() {
    // The array of strings
    const char *array[] = {"Romeo", "and", "Juliet", "is", "a", "tragedy", "by", "William", "Shakespeare"};
    int size = sizeof(array) / sizeof(const char *);

    // Sort the array in alphabetical order
    qsort(array, size, sizeof(const char *), compareStrings);

    // The string to search for
    const char *target = "Juliet";

    // Find the position of the string in the array
    int position = findString(target, array, size);

    // Print the result
    if (position == -1) {
        printf("The string '%s' was not found in the array.\n", target);
    } else {
        printf("The string '%s' was found in the array at position %d.\n", target, position);
    }

    return 0;
}