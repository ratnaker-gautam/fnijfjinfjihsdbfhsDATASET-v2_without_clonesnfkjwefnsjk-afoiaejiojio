//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: portable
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
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

// Function to search for an item in the warehouse
Item* searchItem(char name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return &items[i];
        }
    }
    return NULL;
}

// Function to update the quantity of an item
void updateQuantity(char name, int quantity) {
    Item* item = searchItem(name);
    if (item) {
        item->quantity = quantity;
    }
}

// Function to delete an item from the warehouse
void deleteItem(char name) {
    Item* item = searchItem(name);
    if (item) {
        item->name[0] = '\0';
    }
}

int main() {
    addItem("Apple", 10, 1.20);
    addItem("Banana", 20, 1.50);
    addItem("Orange", 30, 1.80);

    Item* item = searchItem("Apple");
    if (item) {
        printf("Name: %s\n", item->name);
        printf("Quantity: %d\n", item->quantity);
        printf("Price: %.2f\n", item->price);
    }

    updateQuantity("Banana", 15);
    deleteItem("Orange");

    item = searchItem("Apple");
    if (item) {
        printf("Name: %s\n", item->name);
        printf("Quantity: %d\n", item->quantity);
        printf("Price: %.2f\n", item->price);
    }

    return 0;
}