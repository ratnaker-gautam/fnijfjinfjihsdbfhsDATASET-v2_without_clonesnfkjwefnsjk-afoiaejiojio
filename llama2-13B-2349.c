//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent our sorting criteria
struct color {
    char name[20];
    int frequency;
};

// Function to swap two structs
void swap(struct color *a, struct color *b) {
    struct color temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array based on the frequency of the colors
void sort_by_frequency(struct color arr[], int size) {
    int i, j, min_idx;
    for (i = 0; i < size - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j].frequency > arr[min_idx].frequency) {
                min_idx = j;
            }
        }
        swap(&arr[min_idx], &arr[i]);
    }
}

// Function to print the sorted array
void print_sorted(struct color arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s (%d)\n", arr[i].name, arr[i].frequency);
    }
}

int main() {
    // Define an array of structs
    struct color arr[5] = {
        {"Red", 3},
        {"Blue", 2},
        {"Green", 1},
        {"Red", 1},
        {"Blue", 1}
    };

    // Sort the array based on the frequency of the colors
    sort_by_frequency(arr, sizeof(arr) / sizeof(arr[0]));

    // Print the sorted array
    print_sorted(arr, sizeof(arr) / sizeof(arr[0]));

    return 0;
}