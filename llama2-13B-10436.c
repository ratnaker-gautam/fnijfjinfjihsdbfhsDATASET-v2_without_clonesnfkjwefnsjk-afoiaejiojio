//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX_LEN 100

// Structure to hold a single element of the array
typedef struct {
    char name[SORT_MAX_LEN];
    int age;
} person_t;

// Function to sort an array of persons
void sort_persons(person_t *arr, int len) {
    // Check if the length of the array is 0
    if (len == 0) return;

    // Create a temporary array to store the sorted elements
    person_t temp[len];

    // Swap the first element with the last element
    person_t *first = arr;
    person_t *last = arr + len - 1;
    temp[0] = *first;
    *first = *last;
    *last = temp[0];

    // Recursively sort the remaining elements
    sort_persons(arr + 1, len - 1);

    // Reverse the remaining elements
    int i, j;
    for (i = 0; i < len - 1; i++) {
        for (j = 0; j < len - i - 1; j++) {
            if (strcmp(arr[j].name, arr[j + 1].name) > 0) {
                person_t temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Main function
int main() {
    // Create an array of persons
    person_t arr[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 28}
    };

    // Sort the array
    sort_persons(arr, sizeof(arr) / sizeof(arr[0]));

    // Print the sorted array
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}