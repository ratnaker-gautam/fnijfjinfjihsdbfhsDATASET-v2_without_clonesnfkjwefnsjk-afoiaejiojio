//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define SWAP(a, b) { typeof(a) temp = a; a = b; b = temp; }

// Function to compare two integers
int int_compare(const void *a, const void *b) {
    const int *ia = (const int *)a;
    const int *ib = (const int *)b;

    return *ia - *ib;
}

// Function to compare two strings using strcmp()
int str_compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to print an array of integers
void print_int_array(const int *arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to print an array of strings
void print_str_array(const char **arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");
}

// Function to sort an array of integers using qsort()
void qsort_int_array(int *arr, size_t size) {
    qsort(arr, size, sizeof(int), int_compare);
}

// Function to sort an array of strings using qsort()
void qsort_str_array(char **arr, size_t size) {
    qsort(arr, size, sizeof(char *), str_compare);
}

// Main function
int main(void) {
    // Array of integers
    int int_arr[] = {3, 1, 4, 2, 5};
    size_t int_size = sizeof(int_arr) / sizeof(int);

    // Before sorting
    printf("Unsorted integer array: ");
    print_int_array(int_arr, int_size);

    // Sort the array
    qsort_int_array(int_arr, int_size);

    // After sorting
    printf("Sorted integer array: ");
    print_int_array(int_arr, int_size);

    putchar('\n');

    // Array of strings
    const char *str_arr[] = {"apple", "banana", "cherry", "dog", "cat"};
    size_t str_size = sizeof(str_arr) / sizeof(str_arr[0]);

    // Before sorting
    printf("Unsorted string array: ");
    print_str_array(str_arr, str_size);

    // Sort the array
    qsort_str_array(str_arr, str_size);

    // After sorting
    printf("Sorted string array: ");
    print_str_array(str_arr, str_size);

    return 0;
}