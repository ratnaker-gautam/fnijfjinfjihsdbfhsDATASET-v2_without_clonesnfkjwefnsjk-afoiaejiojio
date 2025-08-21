//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold the data to be sorted
typedef struct {
    char name[MAX_LENGTH];
    int age;
} person;

// Function to sort the data
void sort_data(person *array, int size) {
    int i, j, min_index;

    // Step 1: Find the minimum element in the unsorted portion
    for (i = 0; i < size - 1; i++) {
        min_index = i;
        for (j = i + 1; j < size; j++) {
            if (strcmp(array[j].name, array[min_index].name) < 0) {
                min_index = j;
            }
        }
        if (min_index != i) {
            // Swap the minimum element with the current element
            swap(array[i].name, array[min_index].name);
            swap(array[i].age, array[min_index].age);
        }
    }
}

// Function to swap two elements
void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    // Define the array of persons to be sorted
    person array[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 28}
    };

    // Define the size of the array
    int size = sizeof(array) / sizeof(array[0]);

    // Sort the data
    sort_data(array, size);

    // Print the sorted data
    for (int i = 0; i < size; i++) {
        printf("%s %d\n", array[i].name, array[i].age);
    }

    return 0;
}