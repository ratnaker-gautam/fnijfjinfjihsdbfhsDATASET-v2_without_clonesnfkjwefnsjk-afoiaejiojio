//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold a single string and its position in the sorted array
typedef struct {
    char *str;
    int pos;
} str_pos;

// Function to sort an array of strings using the quicksort algorithm
void quicksort(str_pos arr[], int left, int right) {
    int i, j, pivot, min_pos, max_pos;

    // Choose the pivot element
    pivot = arr[left + (right - left) / 2].pos;

    // Partition the array into two subarrays: elements less than the pivot and
    // elements greater than the pivot
    for (i = left + 1; i <= right; i++) {
        if (arr[i].pos < pivot) {
            // Element is less than the pivot, so place it in the left subarray
            swap(arr[i].str, arr[left].str);
            arr[left].pos = i;
            left++;
        } else {
            // Element is greater than the pivot, so place it in the right subarray
            swap(arr[i].str, arr[right].str);
            arr[right].pos = i;
            right--;
        }
    }

    // Recursively sort the left and right subarrays
    quicksort(arr, left, right);
    quicksort(arr, left, right);
}

// Function to swap two strings
void swap(char *a, char *b) {
    char temp[strlen(a)];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

int main() {
    // Create an array of strings
    str_pos arr[10] = {
        {"apple", 0},
        {"banana", 1},
        {"cherry", 2},
        {"date", 3},
        {"elephant", 4},
        {"fig", 5},
        {"grape", 6},
        {"kiwi", 7},
        {"lemon", 8},
        {"mango", 9}
    };

    // Sort the array of strings using the quicksort algorithm
    quicksort(arr, 0, 9);

    // Print the sorted array of strings
    for (int i = 0; i < 10; i++) {
        printf("%d: %s\n", arr[i].pos, arr[i].str);
    }

    return 0;
}