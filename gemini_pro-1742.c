//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the wasteland
#define MAX_ITEMS 100

// Define the structure of a wasteland item
typedef struct {
    char *name;      // Name of the item
    int value;       // Value of the item in caps
    int weight;      // Weight of the item in pounds
} item_t;

// Function to compare two wasteland items by their value
int compare_value(const void *a, const void *b) {
    const item_t *item1 = (const item_t *)a;
    const item_t *item2 = (const item_t *)b;

    return item1->value - item2->value;
}

// Function to compare two wasteland items by their weight
int compare_weight(const void *a, const void *b) {
    const item_t *item1 = (const item_t *)a;
    const item_t *item2 = (const item_t *)b;

    return item1->weight - item2->weight;
}

// Function to print the items in the wasteland
void print_items(item_t *items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%s (%d caps, %d lbs)\n", items[i].name, items[i].value, items[i].weight);
    }
}

int main() {
    // Create an array of wasteland items
    item_t items[] = {
        { "Water", 10, 5 },
        { "Food", 15, 10 },
        { "Ammunition", 20, 5 },
        { "Medical supplies", 25, 10 },
        { "Tools", 30, 15 },
        { "Fuel", 35, 20 },
        { "Weapons", 40, 25 },
        { "Armor", 45, 30 },
        { "Electronics", 50, 15 },
        { "Junk", 5, 5 }
    };

    // Get the number of items in the wasteland
    int num_items = sizeof(items) / sizeof(item_t);

    // Sort the items by value
    printf("Sorting items by value:\n");
    qsort(items, num_items, sizeof(item_t), compare_value);
    print_items(items, num_items);

    // Sort the items by weight
    printf("\nSorting items by weight:\n");
    qsort(items, num_items, sizeof(item_t), compare_weight);
    print_items(items, num_items);

    return 0;
}