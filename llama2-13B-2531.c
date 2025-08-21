//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Define a struct to hold the data to be sorted
struct Person {
    int age;
    char name[20];
};

// Function to swap two structs
void swap(struct Person *a, struct Person *b) {
    struct Person temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the data using selection sort
void sort(struct Person *arr, int n) {
    int i, j, min_idx;

    // Loop through the array n-1 times
    for (i = 0; i < n - 1; i++) {
        // Find the smallest element in the unsorted portion of the array
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j].age < arr[min_idx].age) {
                min_idx = j;
            }
        }

        // Swap the smallest element with the first element of the unsorted portion
        swap(&arr[min_idx], &arr[i]);
    }
}

int main() {
    // Define an array of structs to be sorted
    struct Person arr[5] = {
        {25, "Alice"},
        {30, "Bob"},
        {20, "Charlie"},
        {40, "David"},
        {18, "Eve"}
    };

    // Sort the array using selection sort
    sort(arr, 5);

    // Print the sorted array
    for (int i = 0; i < 5; i++) {
        printf("%d %s\n", arr[i].age, arr[i].name);
    }

    return 0;
}