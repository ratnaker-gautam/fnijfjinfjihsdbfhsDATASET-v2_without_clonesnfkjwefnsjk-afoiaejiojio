//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure for each item in the warehouse
typedef struct {
    char name[50]; // Name of the item
    int quantity; // Quantity of the item
    float price; // Price of the item
} Item;

// Define the structure for the warehouse
typedef struct {
    Item items[MAX_ITEMS]; // Array of items
    int numItems; // Number of items in the warehouse
} Warehouse;

// Function to initialize the warehouse
void initWarehouse(Warehouse* w) {
    w->numItems = 0;
}

// Function to add an item to the warehouse
void addItem(Warehouse* w, Item i) {
    if (w->numItems >= MAX_ITEMS) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }
    w->items[w->numItems++] = i;
}

// Function to remove an item from the warehouse
void removeItem(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->numItems--;
            memmove(&w->items[i], &w->items[i+1], sizeof(Item) * (w->numItems - i));
            break;
        }
    }
}

// Function to update the quantity of an item in the warehouse
void updateQuantity(Warehouse* w, char* name, int qty) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity += qty;
            break;
        }
    }
}

// Function to print the details of all items in the warehouse
void printItems(Warehouse* w) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        printf("Name: %s\n", w->items[i].name);
        printf("Quantity: %d\n", w->items[i].quantity);
        printf("Price: $%.2f\n\n", w->items[i].price);
    }
}

// Function to calculate the total value of all items in the warehouse
float calcTotalValue(Warehouse* w) {
    float total = 0.0;
    int i;
    for (i = 0; i < w->numItems; i++) {
        total += w->items[i].quantity * w->items[i].price;
    }
    return total;
}

int main() {
    Warehouse w;
    initWarehouse(&w);
    addItem(&w, (Item) {"Apple", 10, 1.00});
    addItem(&w, (Item) {"Banana", 20, 0.50});
    addItem(&w, (Item) {"Orange", 30, 0.75});
    printItems(&w);
    updateQuantity(&w, "Apple", 5);
    removeItem(&w, "Banana");
    printItems(&w);
    printf("Total value of items in the warehouse: $%.2f\n", calcTotalValue(&w));
    return 0;
}