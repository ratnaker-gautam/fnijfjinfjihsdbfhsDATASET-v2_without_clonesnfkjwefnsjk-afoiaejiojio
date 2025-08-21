//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure for each item in the warehouse
typedef struct {
    char name[50];
    int quantity;
    double price;
} Item;

// Define the structure for the warehouse
typedef struct {
    Item items[MAX_ITEMS];
    int numItems;
} Warehouse;

// Function to initialize the warehouse with default values
void initWarehouse(Warehouse* w) {
    w->numItems = 0;
}

// Function to add an item to the warehouse
void addItem(Warehouse* w, char* name, int quantity, double price) {
    if (w->numItems >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(w->items[w->numItems].name, name);
    w->items[w->numItems].quantity = quantity;
    w->items[w->numItems].price = price;

    w->numItems++;
}

// Function to remove an item from the warehouse
void removeItem(Warehouse* w, char* name) {
    int i;

    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->numItems--;

            while (i < w->numItems) {
                w->items[i] = w->items[i+1];
                i++;
            }

            break;
        }
    }
}

// Function to update the quantity of an item in the warehouse
void updateQuantity(Warehouse* w, char* name, int quantity) {
    int i;

    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity = quantity;
            break;
        }
    }
}

// Function to print the contents of the warehouse
void printWarehouse(Warehouse* w) {
    int i;

    for (i = 0; i < w->numItems; i++) {
        printf("%s - %d units - $%.2f\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

// Main function
int main() {
    Warehouse w;
    initWarehouse(&w);

    addItem(&w, "Apples", 50, 0.50);
    addItem(&w, "Oranges", 30, 0.75);
    addItem(&w, "Bananas", 20, 0.25);

    printWarehouse(&w);

    removeItem(&w, "Apples");

    printWarehouse(&w);

    updateQuantity(&w, "Oranges", 40);

    printWarehouse(&w);

    return 0;
}