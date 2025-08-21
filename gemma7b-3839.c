//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of items in the store
#define NUM_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Paracetamol", 100, 2.0},
    {"Ibuprofen", 50, 2.5},
    {"Acetaminophen", 75, 3.0},
    {"Nimesaid", 25, 3.5},
    {"Cough Syrup", 120, 4.0},
    {"Bronchodilator", 60, 4.5},
    {"Antihistamine", 30, 5.0},
    {"Digestive Tablets", 40, 5.5},
    {"Antacids", 80, 6.0},
    {"Pepsin", 15, 6.5}
};

// Function to search for an item
int searchItem(char *name) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to add an item
void addItem(char *name, int quantity, float price) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item not added.\n");
}

// Function to update item quantity
void updateItemQuantity(char *name, int quantity) {
    int itemIndex = searchItem(name);
    if (itemIndex != -1) {
        items[itemIndex].quantity = quantity;
    } else {
        printf("Error: Item not found.\n");
    }
}

// Function to update item price
void updateItemPrice(char *name, float price) {
    int itemIndex = searchItem(name);
    if (itemIndex != -1) {
        items[itemIndex].price = price;
    } else {
        printf("Error: Item not found.\n");
    }
}

// Main function
int main() {
    // Add an item
    addItem("Tefagen", 20, 3.2);

    // Update item quantity
    updateItemQuantity("Paracetamol", 120);

    // Update item price
    updateItemPrice("Bronchodilator", 5.0);

    // Search for an item
    int itemIndex = searchItem("Cough Syrup");
    if (itemIndex != -1) {
        printf("Item name: %s\n", items[itemIndex].name);
        printf("Item quantity: %d\n", items[itemIndex].quantity);
        printf("Item price: %.2f\n", items[itemIndex].price);
    } else {
        printf("Item not found.\n");
    }

    return 0;
}