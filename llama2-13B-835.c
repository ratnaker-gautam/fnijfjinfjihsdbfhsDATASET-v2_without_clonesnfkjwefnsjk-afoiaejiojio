//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100

// Structure to hold a single element of the array
typedef struct {
    int value;
    char name[20];
} element_t;

// Function to sort the array using bubble sort
void bubble_sort(element_t arr[SORT_MAX]) {
    int i, j, temp;

    // Set the array to be sorted
    for (i = 0; i < SORT_MAX; i++) {
        arr[i].value = i;
        strcpy(arr[i].name, "Unsorted");
    }

    // Loop until the array is sorted
    for (i = 0; i < SORT_MAX - 1; i++) {
        for (j = 0; j < SORT_MAX - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                temp = arr[j].value;
                arr[j].value = arr[j + 1].value;
                arr[j + 1].value = temp;
                strcpy(arr[j].name, "Sorted");
                strcpy(arr[j + 1].name, "Unsorted");
            }
        }
    }
}

int main() {
    element_t arr[SORT_MAX];

    // Initialize the array with random values
    for (int i = 0; i < SORT_MAX; i++) {
        arr[i].value = rand() % 100;
        strcpy(arr[i].name, "Unsorted");
    }

    // Sort the array using bubble sort
    bubble_sort(arr);

    // Print the sorted array
    for (int i = 0; i < SORT_MAX; i++) {
        printf("%s %d\n", arr[i].name, arr[i].value);
    }

    return 0;
}