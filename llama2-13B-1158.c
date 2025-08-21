//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Structure to hold the search data
typedef struct {
    int arr[ARRAY_SIZE];
    int size;
} search_data;

// Function to initialize the search data
void init_search_data(search_data *data) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        data->arr[i] = i * 2;
    }
    data->size = ARRAY_SIZE;
}

// Function to search for an element in the array
int search(search_data *data, int element) {
    int low = 0;
    int high = data->size - 1;

    // If the element is less than the first element, search from low to high
    if (element < data->arr[low]) {
        while (low <= high) {
            int mid = (low + high) / 2;
            if (data->arr[mid] == element) {
                return mid;
            } else if (data->arr[mid] < element) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return -1; // Not found
    }

    // If the element is greater than the last element, search from low to high
    if (element > data->arr[high]) {
        while (low <= high) {
            int mid = (low + high) / 2;
            if (data->arr[mid] == element) {
                return mid;
            } else if (data->arr[mid] > element) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return -1; // Not found
    }

    // If the element is found, return its index
    return (int)(low + 1);
}

int main() {
    search_data data;
    init_search_data(&data);

    int element = 42;
    int result = search(&data, element);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}