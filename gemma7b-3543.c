//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the warehouse
void addItem(char name, int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}

    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

// Function to find an item in the warehouse
Item* findItem(char name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return &items[i];
        }
    }

    return NULL;
}

// Function to update the quantity of an item in the warehouse
void updateQuantity(char name, int quantity) {
    Item* item = findItem(name);

    if (item) {
        item->quantity = quantity;
    }
}

// Function to remove an item from the warehouse
void removeItem(char name) {
    Item* item = findItem(name);

    if (item) {
        item->name[0] = '\0';
    }
}

int main() {
    addItem("Apple", 10, 1.20);
    addItem("Banana", 15, 1.30);
    addItem("Orange", 20, 1.40);

    Item* item = findItem("Banana");
    printf("Item name: %s, Quantity: %d, Price: %.2f\n", item->name, item->quantity, item->price);

    updateQuantity("Apple", 12);
    removeItem("Orange");

    item = findItem("Apple");
    printf("Item name: %s, Quantity: %d, Price: %.2f\n", item->name, item->quantity, item->price);

    return 0;
}