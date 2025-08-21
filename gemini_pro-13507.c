//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// A curious way to define a macro
#define SWAP(a, b) { a ^= b; b ^= a; a ^= b; }

// A curious way to define a function
void sort(int *arr, int size) {
    int i, j, min_index;
    for (i = 0; i < size - 1; i++) {
        min_index = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            SWAP(arr[i], arr[min_index]);
        }
    }
}

// A curious way to print an array
void print_array(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// A curious way to generate a random array
void generate_random_array(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// A curious way to test the sorting algorithm
int main() {
    int arr[10];

    // Let's conjure up a random array
    generate_random_array(arr, 10);

    // Behold, the enigmatic sorting ritual
    sort(arr, 10);

    // And finally, let's reveal the sorted array
    print_array(arr, 10);

    return 0;
}