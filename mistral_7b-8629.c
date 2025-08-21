//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 9999

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *wh) {
    wh->count = 0;
}

int addItem(Warehouse *wh, const char *name, int quantity) {
    if (wh->count >= MAX_ITEMS) {
        return 0;
    }

    strcpy(wh->items[wh->count].name, name);
    wh->items[wh->count].stock = quantity;
    wh->count++;

    return 1;
}

void displayWarehouse(const Warehouse *wh) {
    printf("Warehouse Inventory:\n");

    for (int i = 0; i < wh->count; i++) {
        printf("%s: %d\n", wh->items[i].name, wh->items[i].stock);
    }
}

int main() {
    Warehouse wh;
    initializeWarehouse(&wh);

    // Adding items to the warehouse
    addItem(&wh, "Apple", 50);
    addItem(&wh, "Banana", 35);
    addItem(&wh, "Orange", 20);
    addItem(&wh, "Grapes", 15);
    addItem(&wh, "Pineapple", 25);

    // Displaying the warehouse inventory
    displayWarehouse(&wh);

    // Updating the stock of an item
    for (int i = 0; i < wh.count; i++) {
        if (strcmp(wh.items[i].name, "Apple") == 0) {
            wh.items[i].stock += 10;
            break;
        }
    }

    // Displaying the updated warehouse inventory
    printf("\nUpdated Warehouse Inventory:\n");
    displayWarehouse(&wh);

    return 0;
}