//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LEN 50
#define MAX_ITEM_QTY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    int qty;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

// Function to add an item to the warehouse
void addItem(Warehouse* w, char* name, int qty) {
    w->numItems++;
    w->items[w->numItems - 1].qty = qty;
    strcpy(w->items[w->numItems - 1].name, name);
}

// Function to remove an item from the warehouse
void removeItem(Warehouse* w, char* name) {
    for (int i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].qty = 0;
            w->numItems--;
            break;
        }
    }
}

// Function to search for an item in the warehouse
int searchItem(Warehouse* w, char* name) {
    for (int i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the warehouse inventory
void printInventory(Warehouse* w) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < w->numItems; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].qty);
    }
}

int main() {
    Warehouse w;
    w.numItems = 0;

    // Add some items to the warehouse
    addItem(&w, "Canned food", 50);
    addItem(&w, "Bottled water", 100);
    addItem(&w, "First aid kit", 20);
    addItem(&w, "Ammunition", 200);

    // Print the initial inventory
    printInventory(&w);

    // Remove some items from the warehouse
    removeItem(&w, "Bottled water");
    removeItem(&w, "Ammunition");

    // Print the updated inventory
    printInventory(&w);

    return 0;
}