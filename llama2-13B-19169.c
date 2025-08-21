//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

// Define a struct to represent our elements
struct element {
    int value;
    char name[20];
};

// Function to sort the array using c-style sorting
void sort_array(struct element arr[ARRAY_SIZE]) {
    int i, j, min_idx;

    // Loop through the array and find the smallest element
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j].value < arr[min_idx].value) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            // Swap the smallest element with the current element
            struct element temp = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i] = temp;
        }
    }
}

int main() {
    struct element arr[ARRAY_SIZE] = {
        {10, "apple"},
        {5, "banana"},
        {20, "cherry"},
        {8, "date"},
        {15, "elephant"},
        {3, "fig"},
        {1, "grape"},
        {6, "kiwi"},
        {12, "lemon"},
        {4, "mango"}
    };

    // Sort the array using c-style sorting
    sort_array(arr);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d - %s\n", arr[i].value, arr[i].name);
    }

    return 0;
}