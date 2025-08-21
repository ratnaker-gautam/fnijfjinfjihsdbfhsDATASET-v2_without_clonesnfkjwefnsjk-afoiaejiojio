//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent our data
struct data {
    int x;
    char name[20];
};

// Define a comparison function to sort by name
int cmp_name(const void *a, const void *b) {
    struct data *da = (struct data *)a;
    struct data *db = (struct data *)b;
    return strcmp(da->name, db->name);
}

// Define a swap function to swap two structs
void swap(struct data *a, struct data *b) {
    struct data temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    // Initialize an array of structs
    struct data arr[5] = {
        { 1, "Alice" },
        { 2, "Bob" },
        { 3, "Charlie" },
        { 4, "David" },
        { 5, "Eve" }
    };

    // Set the number of iterations
    int num_iterations = 10;

    // Set the random seed for reproducibility
    srand(time(NULL));

    // Sort the array of structs randomly
    for (int i = 0; i < num_iterations; i++) {
        // Shuffle the array of structs
        for (int j = 0; j < sizeof(arr) / sizeof(arr[0]); j++) {
            int k = rand() % sizeof(arr) / sizeof(arr[0]);
            swap(&arr[j], &arr[k]);
        }

        // Sort the array of structs using quicksort
        quicksort(arr, 0, sizeof(arr) / sizeof(arr[0]) - 1);

        // Print the sorted array of structs
        for (int j = 0; j < sizeof(arr) / sizeof(arr[0]); j++) {
            printf("%d: %s\n", arr[j].x, arr[j].name);
        }
    }

    return 0;
}

// Define a quicksort function
void quicksort(struct data *arr, int left, int right) {
    // If the array is empty or the range is invalid, return
    if (left > right || left < 0) return;

    // Partition the array into two parts: elements less than the pivot and elements greater than the pivot
    int pivot = arr[left].x;
    int i = left + 1;
    int j = right - 1;

    // Swap elements less than the pivot to the left of the pivot
    while (i <= j) {
        if (arr[i].x < pivot) {
            swap(&arr[i], &arr[left]);
            i++;
        } else {
            j--;
        }
    }

    // Recursively sort the left and right partitions
    if (left < i - 1) quicksort(arr, left, i - 1);
    if (j + 1 < right) quicksort(arr, j + 1, right);
}