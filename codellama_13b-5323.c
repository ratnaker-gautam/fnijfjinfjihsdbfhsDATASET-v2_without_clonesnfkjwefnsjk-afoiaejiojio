//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: paranoid
// A unique C Searching algorithm example program in a paranoid style
#include <stdio.h>
#include <stdlib.h>

// Structure to hold the data
struct data {
    int key;
    char name[20];
};

// Function to sort the data in ascending order
void sort_data(struct data data[], int n) {
    int i, j;
    struct data temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (data[j].key > data[j + 1].key) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

// Function to search for a key in the data
int search_key(struct data data[], int n, int key) {
    int i;
    for (i = 0; i < n; i++) {
        if (data[i].key == key) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Declare and initialize the data
    struct data data[10] = {{1, "Alice"}, {2, "Bob"}, {3, "Charlie"}, {4, "David"}, {5, "Eve"}, {6, "Frank"}, {7, "George"}, {8, "Harry"}, {9, "Ingrid"}, {10, "Julia"}};

    // Sort the data in ascending order
    sort_data(data, 10);

    // Search for a key in the data
    int key = 4;
    int index = search_key(data, 10, key);

    // Print the result
    if (index != -1) {
        printf("Key found at index %d\n", index);
    } else {
        printf("Key not found\n");
    }

    return 0;
}