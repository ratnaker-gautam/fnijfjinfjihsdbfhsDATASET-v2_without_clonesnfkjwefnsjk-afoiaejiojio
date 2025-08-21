//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct for our happy items
struct happy {
    int id;
    char name[20];
    int quantity;
};

// Function to sort our happy items
void sort_happy(struct happy arr[], int size) {
    int i, j, min;

    // Loop through the array and find the smallest element
    for (i = 0; i < size - 1; i++) {
        min = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j].quantity < arr[min].quantity) {
                min = j;
            }
        }
        if (min != i) {
            // Swap the smallest element with the current element
            struct happy temp = arr[min];
            arr[min] = arr[i];
            arr[i] = temp;
        }
    }
}

// Example usage of the sort_happy function
int main() {
    struct happy arr[5] = {
        {1, "Pencil", 5},
        {2, "Eraser", 3},
        {3, "Paper", 2},
        {4, "Ruler", 1},
        {5, "Pen", 4}
    };
    int size = sizeof(arr) / sizeof(arr[0]);

    sort_happy(arr, size);

    // Print the sorted array
    for (int i = 0; i < size; i++) {
        printf("%d. %s (%d)\n", i + 1, arr[i].name, arr[i].quantity);
    }

    return 0;
}