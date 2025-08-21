//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the number of items in the store
#define NUM_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Panadol", 100, 20.0},
    {"Paracetamol", 50, 15.0},
    {"Ibuprofen", 75, 12.0},
    {"Acetaminophen", 25, 18.0},
    {"Tefagen", 40, 22.0},
    {"Calpol", 30, 19.0},
    {"Omez", 60, 16.0},
    {"Digestive Tablets", 80, 13.0},
    {"Antacids", 90, 11.0},
    {"Cough Syrup", 35, 17.0}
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
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, expand the array
    printf("Error: Inventory is full.\n");
}

// Function to update the quantity of an item
void updateQuantity(char *name, int quantity) {
    int itemIndex = searchItem(name);

    if (itemIndex != -1) {
        items[itemIndex].quantity = quantity;
    } else {
        printf("Error: Item not found.\n");
    }
}

// Function to display the items
void displayItems() {
    printf("List of items:\n");
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Add an item
    addItem("Tefagen", 50, 25.0);

    // Update the quantity of an item
    updateQuantity("Panadol", 120);

    // Display the items
    displayItems();

    return 0;
}