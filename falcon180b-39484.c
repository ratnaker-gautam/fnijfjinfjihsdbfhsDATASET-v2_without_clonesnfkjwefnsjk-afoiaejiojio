//Falcon-180B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the number of items
#define NUM_ITEMS 1000

// Define the maximum length of an item name
#define MAX_NAME_LEN 100

// Define the structure for an item
typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Item;

// Function to compare two items based on their price
int compare_items(const void *a, const void *b) {
    const Item *item1 = a;
    const Item *item2 = b;

    if (item1->price < item2->price) {
        return -1;
    } else if (item1->price > item2->price) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the top N items with the highest price
void print_top_items(Item items[], int num_items, int top_n) {
    qsort(items, num_items, sizeof(Item), compare_items);

    printf("Top %d items with the highest price:\n", top_n);
    for (int i = 0; i < top_n && i < num_items; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    // Initialize the items
    Item items[NUM_ITEMS];
    for (int i = 0; i < NUM_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = rand() % 1000 + 1;
        items[i].quantity = rand() % 50 + 1;
    }

    // Print the top 10 items with the highest price
    print_top_items(items, NUM_ITEMS, 10);

    return 0;
}