//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the data to be sorted
typedef struct {
    int value;
    char name[20];
} data_t;

// Function to sort the data
void sort_data(data_t *arr, int len) {
    // Step 1: Check if the length of the array is 0 or 1
    if (len <= 1) {
        return;
    }

    // Step 2: Partition the array into two halves
    int mid = len / 2;
    for (int i = 0; i < len; i++) {
        if (i < mid) {
            arr[i].value = arr[i].value * 2;
            strcpy(arr[i].name, "Left");
        } else {
            arr[i].value = arr[i].value / 2;
            strcpy(arr[i].name, "Right");
        }
    }

    // Step 3: Recursively sort the two halves
    sort_data(arr, mid);
    sort_data(arr + mid, len - mid);

    // Step 4: Combine the two sorted halves
    for (int i = 0; i < len; i++) {
        if (i < mid) {
            arr[i].value = arr[i].value + arr[i + mid].value;
            strcpy(arr[i].name, arr[i + mid].name);
        }
    }
}

int main() {
    // Create an array of data to be sorted
    data_t arr[5] = {{5, "Left"}, {2, "Left"}, {8, "Right"}, {3, "Right"}, {1, "Right"}};

    // Sort the data
    sort_data(arr, sizeof(arr) / sizeof(arr[0]));

    // Print the sorted data
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
        printf("%d %s\n", arr[i].value, arr[i].name);
    }

    return 0;
}