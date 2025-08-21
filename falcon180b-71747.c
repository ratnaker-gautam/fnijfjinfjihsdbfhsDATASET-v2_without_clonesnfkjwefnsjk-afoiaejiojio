//Falcon-180B DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100

// Define the structure of an item
typedef struct {
    char name[50];
    float price;
    int quantity;
} Item;

// Function to compare two items based on their prices
int comparePrices(const void *a, const void *b) {
    const Item *itemA = (const Item *)a;
    const Item *itemB = (const Item *)b;

    if (itemA->price < itemB->price) {
        return -1;
    } else if (itemA->price > itemB->price) {
        return 1;
    } else {
        return 0;
    }
}

// Function to generate random data for the items
void generateRandomData(Item items[], int numItems) {
    srand(time(NULL));

    for (int i = 0; i < numItems; i++) {
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = rand() % 1000 + 1;
        items[i].quantity = rand() % 50 + 1;
    }
}

int main() {
    // Initialize the items array with random data
    Item items[MAX_ITEMS];
    generateRandomData(items, MAX_ITEMS);

    // Sort the items by price in ascending order
    qsort(items, MAX_ITEMS, sizeof(Item), comparePrices);

    // Print the sorted items
    printf("Sorted items by price in ascending order:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: $%.2f (%d in stock)\n", items[i].name, items[i].price, items[i].quantity);
    }

    return 0;
}