//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Define a structure to represent a person
typedef struct {
    char name[20];
    int age;
} person_t;

// Define a function to swap two elements in an array
void swap(person_t arr[], int i, int j) {
    person_t temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Define a function to sort the array using bubble sort
void bubble_sort(person_t arr[], int n) {
    int i, j;

    // Loop until the array is sorted
    for (i = 0; i < n - 1; i++) {
        // Loop through the array from the current index to the end
        for (j = i + 1; j < n; j++) {
            // Check if the current element is greater than the one after it
            if (arr[i].age > arr[j].age) {
                // Swap the two elements
                swap(arr, i, j);
            }
        }
    }
}

int main() {
    // Define an array of people
    person_t arr[ARRAY_SIZE] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 25},
        {"Frank", 40},
        {"Grace", 30},
        {"Helen", 25},
        {"Ivan", 35}
    };

    // Sort the array using bubble sort
    bubble_sort(arr, ARRAY_SIZE);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}