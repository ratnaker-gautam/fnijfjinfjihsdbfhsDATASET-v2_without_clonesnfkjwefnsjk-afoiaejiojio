//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Struct to represent a person
struct person {
    char name[50];
    int age;
    int height;
};

// Function to sort an array of persons based on their height
void sort_by_height(struct person arr[ARRAY_SIZE]) {
    int i, j, min_index;

    // Find the minimum index
    min_index = 0;
    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i].height < arr[min_index].height) {
            min_index = i;
        }
    }

    // Swap the elements
    for (j = ARRAY_SIZE - 1; j > min_index; j--) {
        struct person temp = arr[j];
        arr[j] = arr[min_index];
        arr[min_index] = temp;
    }
}

int main() {
    struct person arr[ARRAY_SIZE] = {
        {"Alice", 25, 160},
        {"Bob", 30, 180},
        {"Charlie", 20, 170},
        {"David", 35, 190},
        {"Eve", 28, 165},
        {"Frank", 40, 185},
        {"Grace", 22, 155},
        {"Helen", 32, 175},
        {"Ivy", 24, 165},
        {"Jim", 38, 195}
    };

    // Sort the array based on height
    sort_by_height(arr);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%s %d %d\n", arr[i].name, arr[i].age, arr[i].height);
    }

    return 0;
}