//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: accurate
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
    {"Paracetamol", 100, 2.50},
    {"Ibuprofen", 80, 2.25},
    {"Acetaminophen", 60, 2.75},
    {"Tefagen", 40, 3.00},
    {"Digestive Tablets", 30, 2.00},
    {"Pepsin", 20, 1.75},
    {"Ceftriaxone", 15, 4.00},
    {"Levofloxacin", 12, 3.50},
    {"Metronidazole", 8, 3.25},
    {"Azithromycin", 6, 2.75}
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
void addItem(char *name, int quantity, double price) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
}

// Function to remove an item
void removeItem(char *name) {
    int index = searchItem(name);
    if (index != -1) {
        items[index].quantity = 0;
        printf("Item %s removed successfully.\n", name);
    } else {
        printf("Item not found.\n");
    }
}

// Function to display all items
void displayItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%s: %d, Price: %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Add an item
    addItem("Test Item", 50, 3.50);

    // Display all items
    displayItems();

    // Remove an item
    removeItem("Test Item");

    // Display all items after removal
    displayItems();

    return 0;
}