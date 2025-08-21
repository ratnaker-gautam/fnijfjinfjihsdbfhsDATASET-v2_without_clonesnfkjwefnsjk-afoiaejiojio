//Falcon-180B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Struct for the items to be sorted
typedef struct {
    int id;
    char name[20];
    int value;
} Item;

// Function to randomly generate an item
void generateItem(Item* item) {
    item->id = rand() % MAX_SIZE;
    sprintf(item->name, "Item %d", item->id);
    item->value = rand() % 100;
}

// Function to compare two items
int compareItems(const void* a, const void* b) {
    const Item* itemA = (const Item*)a;
    const Item* itemB = (const Item*)b;

    if (itemA->value < itemB->value) {
        return -1;
    } else if (itemA->value > itemB->value) {
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of items
    Item items[MAX_SIZE];

    // Populate the array with random items
    for (int i = 0; i < MAX_SIZE; i++) {
        generateItem(&items[i]);
    }

    // Sort the array using qsort
    qsort(items, MAX_SIZE, sizeof(Item), compareItems);

    // Print the sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("ID: %d\nName: %s\nValue: %d\n", items[i].id, items[i].name, items[i].value);
    }

    return 0;
}