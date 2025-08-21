//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold our data
struct my_data {
    int id;
    char name[20];
    int age;
};

// Define a function to sort our data
void sort_data(struct my_data arr[], int len) {
    int i, j, min_idx;

    // Loop through the array and find the smallest element
    for (i = 0; i < len - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < len; j++) {
            if (arr[j].id < arr[min_idx].id) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            // Swap the smallest element with the current element
            struct my_data temp = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i] = temp;
        }
    }
}

int main() {
    // Create an array of structs
    struct my_data arr[5] = {
        {1, "John", 25},
        {2, "Jane", 30},
        {3, "Bob", 35},
        {4, "Alice", 20},
        {5, "Mike", 40}
    };

    // Sort the array
    sort_data(arr, 5);

    // Print the sorted array
    for (int i = 0; i < 5; i++) {
        printf("%d, %s, %d\n", arr[i].id, arr[i].name, arr[i].age);
    }

    return 0;
}