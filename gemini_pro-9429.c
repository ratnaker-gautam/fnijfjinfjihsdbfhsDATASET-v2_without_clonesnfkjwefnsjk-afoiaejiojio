//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of items
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct {
    int value;
    int weight;
} Item;

// Define the structure of a knapsack
typedef struct {
    int capacity;
    Item items[MAX_ITEMS];
    int num_items;
} Knapsack;

// Function to compare two items based on their value-to-weight ratio
int compare_items(const void *a, const void *b) {
    const Item *item1 = (const Item *)a;
    const Item *item2 = (const Item *)b;

    double ratio1 = (double)item1->value / item1->weight;
    double ratio2 = (double)item2->value / item2->weight;

    if (ratio1 > ratio2) {
        return -1;
    } else if (ratio1 < ratio2) {
        return 1;
    } else {
        return 0;
    }
}

// Function to initialize a knapsack
void initialize_knapsack(Knapsack *knapsack, int capacity) {
    knapsack->capacity = capacity;
    knapsack->num_items = 0;
}

// Function to add an item to a knapsack
void add_item_to_knapsack(Knapsack *knapsack, Item item) {
    knapsack->items[knapsack->num_items] = item;
    knapsack->num_items++;
}

// Function to solve the knapsack problem using the greedy algorithm
void solve_knapsack_problem(Knapsack *knapsack) {
    // Sort the items in descending order of value-to-weight ratio
    qsort(knapsack->items, knapsack->num_items, sizeof(Item), compare_items);

    // Iterate over the items and add them to the knapsack until the capacity is reached
    int i;
    for (i = 0; i < knapsack->num_items; i++) {
        if (knapsack->capacity >= knapsack->items[i].weight) {
            knapsack->capacity -= knapsack->items[i].weight;
            add_item_to_knapsack(knapsack, knapsack->items[i]);
        }
    }
}

// Function to print the contents of a knapsack
void print_knapsack(Knapsack *knapsack) {
    printf("Items in the knapsack:\n");
    int i;
    for (i = 0; i < knapsack->num_items; i++) {
        printf("Item %d: value = %d, weight = %d\n", i + 1, knapsack->items[i].value, knapsack->items[i].weight);
    }
}

// Main function
int main() {
    // Initialize a knapsack with a capacity of 50
    Knapsack knapsack;
    initialize_knapsack(&knapsack, 50);

    // Add items to the knapsack
    Item item1 = {10, 20};
    Item item2 = {20, 30};
    Item item3 = {30, 40};
    add_item_to_knapsack(&knapsack, item1);
    add_item_to_knapsack(&knapsack, item2);
    add_item_to_knapsack(&knapsack, item3);

    // Solve the knapsack problem
    solve_knapsack_problem(&knapsack);

    // Print the contents of the knapsack
    print_knapsack(&knapsack);

    return 0;
}