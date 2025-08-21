//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Define a structure to store the items in the array
typedef struct {
    int id;
    char name[20];
    float price;
} Item;

// Function to compare two items based on their ID
int compare(const void *a, const void *b) {
    const Item *item1 = a;
    const Item *item2 = b;

    if (item1->id < item2->id) {
        return -1;
    } else if (item1->id > item2->id) {
        return 1;
    } else {
        return 0;
    }
}

// Function to search for an item in the array
int search(Item arr[], int size, int id) {
    int result = -1;

    // Sort the array based on the ID of the items
    qsort(arr, size, sizeof(Item), compare);

    // Search for the item with the given ID
    for (int i = 0; i < size; i++) {
        if (arr[i].id == id) {
            result = i;
            break;
        }
    }

    return result;
}

int main() {
    Item arr[] = {
        {1, "Item 1", 10.50},
        {2, "Item 2", 20.00},
        {3, "Item 3", 15.25},
        {4, "Item 4", 5.75},
        {5, "Item 5", 8.00}
    };

    int size = sizeof(arr) / sizeof(arr[0]);
    int id = 3;

    // Search for the item with the given ID
    int index = search(arr, size, id);

    if (index == -1) {
        printf("Item not found.\n");
    } else {
        printf("Item found at index %d.\n", index);
    }

    return 0;
}