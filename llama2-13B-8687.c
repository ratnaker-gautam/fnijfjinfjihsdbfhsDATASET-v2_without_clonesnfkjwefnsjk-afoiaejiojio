//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold a single name and its frequency
typedef struct {
    char name[MAX_LENGTH];
    int frequency;
} name_frequency;

// Function to sort an array of name_frequency structures by frequency
void sort_by_frequency(name_frequency arr[], int size) {
    int i, j, min_idx;
    name_frequency min;

    // Find the minimum frequency in the array
    min.frequency = arr[0].frequency;
    min.name[0] = arr[0].name[0];
    for (i = 1; i < size; i++) {
        if (arr[i].frequency < min.frequency) {
            min.frequency = arr[i].frequency;
            min.name[0] = arr[i].name[0];
        }
    }

    // Swap the min element with the first element
    for (i = 0; i < size; i++) {
        if (arr[i].name[0] == min.name[0]) {
            swap(arr[i].name, min.name);
            swap(arr[i].frequency, min.frequency);
        }
    }
}

// Function to swap two strings
void swap(char *a, char *b) {
    char temp[2];
    temp[0] = *a;
    temp[1] = *b;
    *a = *b;
    *b = *a;
}

int main() {
    int i, size;
    name_frequency arr[MAX_LENGTH];

    // Read names and frequencies from the user
    printf("Enter names and their frequencies (press enter for last name): ");
    for (i = 0; i < MAX_LENGTH; i++) {
        scanf("%s %d", arr[i].name, &arr[i].frequency);
        if (arr[i].frequency == 0) break;
    }

    // Sort the array by frequency
    sort_by_frequency(arr, i);

    // Print the sorted array
    for (i = 0; i < i; i++) {
        printf("%s (%d)\n", arr[i].name, arr[i].frequency);
    }

    return 0;
}