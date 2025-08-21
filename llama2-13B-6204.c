//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Structure to hold an integer and its index in the array
typedef struct {
    int value;
    int index;
} int_index_t;

// Function to generate a random integer and its index in the array
int generate_random_index(int array_size) {
    int i = (int)random() % array_size;
    return i;
}

// Function to swap two elements in the array
void swap(int *arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using selection sort
void sort(int arr[ARRAY_SIZE]) {
    int i, j, min_index;

    // Select the first element as the smallest
    min_index = 0;
    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] < arr[min_index]) {
            min_index = i;
        }
    }

    // Swap the smallest element with the first element
    swap(arr, min_index, 0);

    // Repeat the selection process until the end of the array
    for (j = 1; j < ARRAY_SIZE - 1; j++) {
        // Select the next smallest element
        min_index = j + 1;
        for (i = j + 1; i < ARRAY_SIZE; i++) {
            if (arr[i] < arr[min_index]) {
                min_index = i;
            }
        }

        // Swap the smallest element with the current first element
        swap(arr, min_index, j);
    }
}

int main() {
    int arr[ARRAY_SIZE] = {65, 23, 98, 42, 17, 76, 35, 21, 58};
    int i, j;

    // Generate a random index and swap the element at that index with the first element
    int random_index = generate_random_index(ARRAY_SIZE);
    swap(arr, random_index, 0);

    // Sort the array using selection sort
    sort(arr);

    // Print the sorted array
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}