//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: multivariable
/*
 * Program to sort a multivariable array in ascending order using bubble sort.
 */

#include <stdio.h>

// Structure to store the variables
struct data {
    int x;
    int y;
    int z;
};

// Function to swap the values of two variables
void swap(struct data *a, struct data *b) {
    int temp = a->x;
    a->x = b->x;
    b->x = temp;

    temp = a->y;
    a->y = b->y;
    b->y = temp;

    temp = a->z;
    a->z = b->z;
    b->z = temp;
}

// Function to sort the array in ascending order
void bubble_sort(struct data arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].x > arr[j + 1].x) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to print the sorted array
void print_array(struct data arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("{%d, %d, %d}\n", arr[i].x, arr[i].y, arr[i].z);
    }
}

int main() {
    // Define the array to be sorted
    struct data arr[5] = {
        {3, 2, 1},
        {4, 5, 6},
        {1, 3, 5},
        {2, 4, 7},
        {3, 5, 9}
    };

    // Sort the array
    bubble_sort(arr, 5);

    // Print the sorted array
    print_array(arr, 5);

    return 0;
}