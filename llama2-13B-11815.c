//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

// Define a structure to represent the elements of the array
struct element {
    char name[20];
    int age;
};

// Function to sort the array of elements
void sort_array(struct element arr[ARRAY_SIZE]) {
    int i, j, min_idx;
    struct element temp;

    // Visualize the sorting process as a dance
    printf("Sorting the array of elements...\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("Dancer %d: %s (%d years old)\n", i + 1, arr[i].name, arr[i].age);
    }

    // Start the dance by selecting the first dancer
    min_idx = 0;
    for (i = 1; i < ARRAY_SIZE; i++) {
        // Check if the current dancer is younger than the previous one
        if (arr[i].age < arr[min_idx].age) {
            min_idx = i;
        }
    }

    // Swap the current dancer with the youngest one
    temp = arr[min_idx];
    arr[min_idx] = arr[0];
    arr[0] = temp;

    // Update the index of the youngest dancer
    min_idx = 0;

    // Repeat the dance for the remaining dancers
    for (i = 1; i < ARRAY_SIZE; i++) {
        // Check if the current dancer is younger than the previous one
        if (arr[i].age < arr[min_idx].age) {
            min_idx = i;
        }

        // Swap the current dancer with the youngest one
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    struct element arr[ARRAY_SIZE] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28},
        {"Frank", 40},
        {"Grace", 22},
        {"Helen", 32},
        {"Ivy", 24}
    };

    // Sort the array of elements
    sort_array(arr);

    // Print the sorted array of elements
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s (%d years old)\n", i + 1, arr[i].name, arr[i].age);
    }

    return 0;
}