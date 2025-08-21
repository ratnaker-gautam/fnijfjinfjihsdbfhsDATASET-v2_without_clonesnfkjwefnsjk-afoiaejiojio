//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definition of the structure to be searched
typedef struct {
    int key;
    char name[20];
} data_t;

// Function to search the data array
int search(data_t* array, int low, int high, int key) {
    // Calculate the middle index
    int mid = (low + high) / 2;

    // Compare the key with the middle index element
    if (array[mid].key == key) {
        // Found the key, return the index
        return mid;
    }

    // If the key is less than the middle index element,
    // search the left half of the array
    if (array[mid].key < key) {
        return search(array, low, mid - 1, key);
    }

    // If the key is greater than the middle index element,
    // search the right half of the array
    return search(array, mid + 1, high, key);
}

int main() {
    // Define the data array
    data_t arr[10] = {
        {1, "John"},
        {2, "Jane"},
        {3, "Bob"},
        {4, "Alice"},
        {5, "Mike"},
        {6, "Emma"},
        {7, "Tom"},
        {8, "Lily"},
        {9, "David"}
    };

    // Search the array for a specific key
    int index = search(arr, 0, 9, 7);

    // Print the found index or "Not Found"
    if (index != -1) {
        printf("Found at index %d\n", index);
    } else {
        printf("Not Found\n");
    }

    return 0;
}