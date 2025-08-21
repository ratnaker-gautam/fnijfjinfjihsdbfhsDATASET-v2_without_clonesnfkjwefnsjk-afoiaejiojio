//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QTY 1000

// Define a structure to represent a warehouse item
typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int qty;
} WarehouseItem;

// Define a structure to represent a warehouse
typedef struct {
    WarehouseItem items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

// Function to initialize a warehouse
void initWarehouse(Warehouse* w) {
    w->numItems = 0;
}

// Function to add an item to the warehouse
void addItem(Warehouse* w, char* name, int qty) {
    if (w->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full!\n");
        return;
    }

    strcpy(w->items[w->numItems].name, name);
    w->items[w->numItems].qty = qty;
    w->numItems++;
}

// Function to remove an item from the warehouse
void removeItem(Warehouse* w, char* name, int qty) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            if (w->items[i].qty >= qty) {
                w->items[i].qty -= qty;
                return;
            } else {
                printf("Error: Insufficient quantity of item '%s'!\n", name);
                return;
            }
        }
    }

    printf("Error: Item '%s' not found in warehouse!\n", name);
}

// Function to display the contents of a warehouse
void displayWarehouse(Warehouse* w) {
    int i;
    printf("Warehouse Contents:\n");
    for (i = 0; i < w->numItems; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].qty);
    }
}

int main() {
    Warehouse w;
    initWarehouse(&w);
    addItem(&w, "Apples", 100);
    addItem(&w, "Oranges", 50);
    displayWarehouse(&w);
    removeItem(&w, "Apples", 10);
    displayWarehouse(&w);
    return 0;
}