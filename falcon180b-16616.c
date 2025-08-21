//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

// Define the structure for each item in the warehouse
typedef struct {
    char itemName[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

// Define the structure for the warehouse
typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

// Initialize a new warehouse
void initWarehouse(Warehouse *warehouse) {
    warehouse->numItems = 0;
}

// Add an item to the warehouse
void addItem(Warehouse *warehouse, char *itemName, int quantity) {
    Item newItem;
    strcpy(newItem.itemName, itemName);
    newItem.quantity = quantity;

    if (warehouse->numItems < MAX_WAREHOUSE_SIZE) {
        warehouse->items[warehouse->numItems] = newItem;
        warehouse->numItems++;
    } else {
        printf("Error: Warehouse is full.\n");
    }
}

// Remove an item from the warehouse
void removeItem(Warehouse *warehouse, char *itemName) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            warehouse->numItems--;
            memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (warehouse->numItems - i));
            break;
        }
    }
}

// Check the quantity of an item in the warehouse
int checkItemQuantity(Warehouse *warehouse, char *itemName) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            return warehouse->items[i].quantity;
        }
    }
    return -1;
}

// Print the contents of the warehouse
void printWarehouse(Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%s - %d\n", warehouse->items[i].itemName, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    initWarehouse(&myWarehouse);

    addItem(&myWarehouse, "Apples", 100);
    addItem(&myWarehouse, "Oranges", 50);
    addItem(&myWarehouse, "Bananas", 25);

    printWarehouse(&myWarehouse);

    removeItem(&myWarehouse, "Apples");

    printWarehouse(&myWarehouse);

    int appleQuantity = checkItemQuantity(&myWarehouse, "Apples");
    if (appleQuantity == -1) {
        printf("No apples found in the warehouse.\n");
    } else {
        printf("There are %d apples in the warehouse.\n", appleQuantity);
    }

    return 0;
}