//Falcon-180B DATASET v1.0 Category: Sorting ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Define a structure for our data
typedef struct {
    int id;
    char name[20];
} Data;

// Define a function for comparing two data objects
int compare(const void* a, const void* b) {
    Data* dataA = (Data*)a;
    Data* dataB = (Data*)b;

    if (dataA->id < dataB->id) {
        return -1;
    } else if (dataA->id > dataB->id) {
        return 1;
    } else {
        return 0;
    }
}

// Define a function for swapping two data objects
void swap(Data* a, Data* b) {
    Data temp = *a;
    *a = *b;
    *b = temp;
}

// Define a function for sorting an array of data objects
void sort(Data* arr, int size) {
    qsort(arr, size, sizeof(Data), compare);
}

// Define a function for printing an array of data objects
void print(Data* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].id, arr[i].name);
    }
}

int main() {
    // Define an array of data objects
    Data arr[] = {{3, "Alice"}, {1, "Bob"}, {2, "Charlie"}, {4, "Dave"}};

    // Sort the array
    sort(arr, sizeof(arr) / sizeof(arr[0]));

    // Print the sorted array
    printf("Sorted array:\n");
    print(arr, sizeof(arr) / sizeof(arr[0]));

    return 0;
}