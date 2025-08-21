//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char *name, int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

// Function to search for an item
Item *searchItem(char *name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return &items[i];
        }
    }
    return NULL;
}

// Function to update the quantity of an item
void updateQuantity(char *name, int newQuantity) {
    Item *item = searchItem(name);
    if (item) {
        item->quantity = newQuantity;
    }
}

// Function to calculate the total cost of an item
float calculateTotalCost(char *name) {
    Item *item = searchItem(name);
    if (item) {
        return item->quantity * item->price;
    }
    return 0.0;
}

int main() {
    addItem("Paracetamol", 20, 5.0);
    addItem("Ibuprofen", 10, 6.0);
    addItem("Tylenol", 15, 4.0);

    Item *item = searchItem("Paracetamol");
    if (item) {
        printf("Name: %s\n", item->name);
        printf("Quantity: %d\n", item->quantity);
        printf("Price: %.2f\n", item->price);
        printf("Total cost: %.2f\n", calculateTotalCost("Paracetamol"));
    }

    updateQuantity("Ibuprofen", 12);
    item = searchItem("Ibuprofen");
    if (item) {
        printf("Name: %s\n", item->name);
        printf("Quantity: %d\n", item->quantity);
    }

    return 0;
}