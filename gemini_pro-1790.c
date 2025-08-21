//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the list
#define MAX_ITEMS 100

// Define the structure of an item in the list
typedef struct {
    int id;
    char name[50];
    double price;
} Item;

// Define the function to compare two items
int compare_items(const void *a, const void *b) {
    Item *item1 = (Item *)a;
    Item *item2 = (Item *)b;

    return strcmp(item1->name, item2->name);
}

// Define the function to search for an item in the list
Item *search_item(Item *list, int size, char *name) {
    // Use binary search to find the item in the list
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        Item *item = &list[mid];

        int result = strcmp(item->name, name);

        if (result == 0) {
            return item;
        } else if (result < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    // The item was not found in the list
    return NULL;
}

// Define the main function
int main() {
    // Create a list of items
    Item list[] = {
        {1, "Apple", 1.0},
        {2, "Banana", 2.0},
        {3, "Orange", 3.0},
        {4, "Grape", 4.0},
        {5, "Strawberry", 5.0}
    };

    // Get the size of the list
    int size = sizeof(list) / sizeof(list[0]);

    // Sort the list by name
    qsort(list, size, sizeof(Item), compare_items);

    // Search for an item in the list
    char *name = "Apple";
    Item *item = search_item(list, size, name);

    // Print the item if it was found
    if (item != NULL) {
        printf("Found item: %s\n", item->name);
    } else {
        printf("Item not found\n");
    }

    return 0;
}