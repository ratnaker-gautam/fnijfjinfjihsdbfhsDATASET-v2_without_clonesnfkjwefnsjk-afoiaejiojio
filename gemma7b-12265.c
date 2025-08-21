//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: romantic
#include <stdio.h>
#include <string.h>

// Define the inventory structure
typedef struct InventoryItem {
    char name[50];
    int quantity;
    double price;
} InventoryItem;

// Create an array of inventory items
InventoryItem items[] = {
    {"Rose Gold Diamond Ring", 10, 1000.0},
    {"Platinum Wedding Band", 5, 1500.0},
    {"Diamond Stud Earrings", 15, 800.0},
    {"Gold Necklace", 7, 900.0},
    {"Silver Bracelet", 12, 600.0}
};

// Function to find an item in the inventory
InventoryItem* findItem(char* name) {
    for (int i = 0; i < sizeof(items) / sizeof(InventoryItem); i++) {
        if (strcmp(name, items[i].name) == 0) {
            return &items[i];
        }
    }
    return NULL;
}

// Function to update the quantity of an item
void updateQuantity(char* name, int quantity) {
    InventoryItem* item = findItem(name);
    if (item) {
        item->quantity = quantity;
    }
}

// Function to display the inventory
void displayInventory() {
    for (int i = 0; i < sizeof(items) / sizeof(InventoryItem); i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Update the quantity of the Diamond Stud Earrings to 20
    updateQuantity("Diamond Stud Earrings", 20);

    // Display the inventory
    displayInventory();

    return 0;
}