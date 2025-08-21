//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char itemName[MAX_ITEM_NAME_LEN];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

void initWarehouse(Warehouse* wh) {
    wh->numItems = 0;
}

void addItem(Warehouse* wh, const char* itemName, int quantity) {
    if (wh->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item* newItem = &wh->items[wh->numItems];
    strncpy(newItem->itemName, itemName, MAX_ITEM_NAME_LEN);
    newItem->quantity = quantity;

    wh->numItems++;
}

void removeItem(Warehouse* wh, const char* itemName) {
    int i;
    for (i = 0; i < wh->numItems; i++) {
        if (strcmp(wh->items[i].itemName, itemName) == 0) {
            wh->items[i].quantity = 0;
            wh->numItems--;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void updateItemQuantity(Warehouse* wh, const char* itemName, int quantity) {
    int i;
    for (i = 0; i < wh->numItems; i++) {
        if (strcmp(wh->items[i].itemName, itemName) == 0) {
            wh->items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void printWarehouse(Warehouse* wh) {
    printf("Warehouse:\n");
    printf("=================\n");

    int i;
    for (i = 0; i < wh->numItems; i++) {
        printf("%s - %d\n", wh->items[i].itemName, wh->items[i].quantity);
    }
}

int main() {
    Warehouse wh;
    initWarehouse(&wh);

    addItem(&wh, "Apples", 100);
    addItem(&wh, "Oranges", 200);
    addItem(&wh, "Bananas", 300);

    printWarehouse(&wh);

    removeItem(&wh, "Bananas");

    printWarehouse(&wh);

    updateItemQuantity(&wh, "Apples", 50);

    printWarehouse(&wh);

    return 0;
}