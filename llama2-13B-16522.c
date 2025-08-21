//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sort an array of strings
void sort_strings(char *arr[], int len) {
    int i, j, min_idx;

    // Step 1: Find the minimum element
    min_idx = 0;
    for (i = 1; i < len; i++) {
        if (strlen(arr[i]) < strlen(arr[min_idx])) {
            min_idx = i;
        }
    }

    // Step 2: Swap the minimum element with the first element
    strcpy(arr[0], arr[min_idx]);

    // Step 3: Repeat steps 1 and 2 until the end of the array
    for (i = 1; i < len; i++) {
        min_idx = i;
        for (j = i + 1; j < len; j++) {
            if (strlen(arr[j]) < strlen(arr[min_idx])) {
                min_idx = j;
            }
        }
        strcpy(arr[i], arr[min_idx]);
    }
}

int main() {
    char arr[MAX_LENGTH][50];
    int len = sizeof(arr) / sizeof(arr[0]);

    // Initialize the array with random strings
    for (int i = 0; i < len; i++) {
        printf("Enter a string (%d/%d): ", i + 1, len);
        fgets(arr[i], 50, stdin);
    }

    // Sort the array of strings
    sort_strings(arr, len);

    // Print the sorted array of strings
    for (int i = 0; i < len; i++) {
        printf("%s\n", arr[i]);
    }

    return 0;
}