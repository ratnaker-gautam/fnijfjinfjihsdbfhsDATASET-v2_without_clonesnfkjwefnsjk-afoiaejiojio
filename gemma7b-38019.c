//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Define the number of items in the store
#define NUM_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Paracetamol", 200, 2.5},
    {"Ibuprofen", 150, 3.0},
    {"Acetaminophen", 100, 2.0},
    {"Tefagen", 50, 4.0},
    {"Cough Syrup", 75, 3.5},
    {"Nasal Spray", 25, 4.2},
    {"Opiates", 12, 5.0},
    {"Bandages", 100, 1.5},
    {"Creams", 50, 2.0},
    {"Lotions", 25, 1.8}
};

// Function to search for an item
int searchItem(char *name) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(name, items[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of an item
void updateQuantity(int index, int quantity) {
    items[index].quantity = quantity;
}

// Function to display the items in the store
void displayItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Search for an item
    int itemIndex = searchItem("Paracetamol");
    if (itemIndex != -1) {
        // Update the quantity of the item
        updateQuantity(itemIndex, 250);
    }

    // Display the items in the store
    displayItems();

    return 0;
}