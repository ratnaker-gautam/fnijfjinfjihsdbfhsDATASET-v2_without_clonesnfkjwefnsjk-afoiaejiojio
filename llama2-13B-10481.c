//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Define a struct to represent the data to be sorted
struct data {
    int id;
    char name[20];
};

// Define a function to compare two structs
int cmp(const void *a, const void *b) {
    struct data *da = a;
    struct data *db = b;
    if (da->id < db->id) {
        return -1;
    } else if (da->id > db->id) {
        return 1;
    } else {
        return strcmp(da->name, db->name);
    }
}

int main() {
    // Generate some random data to sort
    struct data data[ARRAY_SIZE] = {
        {1, "John"},
        {2, "Jane"},
        {3, "Bob"},
        {4, "Alice"},
        {5, "Charlie"},
        {6, "David"},
        {7, "Emily"},
        {8, "Frank"},
        {9, "Grace"},
        {10, "Henry"}
    };

    // Generate a random shuffle of the data
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int j = rand() % ARRAY_SIZE;
        struct data temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }

    // Sort the data using quicksort
    quicksort(data, 0, ARRAY_SIZE - 1);

    // Print the sorted data
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d - %s\n", data[i].id, data[i].name);
    }

    return 0;
}

// Define a function to perform a quicksort on an array
void quicksort(struct data *data, int left, int right) {
    int pivot = partition(data, left, right);
    if (left < pivot) {
        quicksort(data, left, pivot - 1);
    }
    if (pivot + 1 < right) {
        quicksort(data, pivot + 1, right);
    }
}

// Define a function to partition an array around a pivot element
int partition(struct data *data, int left, int right) {
    int pivot = data[left].id;
    int i = left + 1;
    for (int j = left + 1; j <= right; j++) {
        if (data[j].id < pivot) {
            i++;
            swap(data, i, j);
        }
    }
    swap(data, left, i - 1);
    return i - 1;
}

// Define a function to swap two elements in an array
void swap(struct data *data, int i, int j) {
    struct data temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}