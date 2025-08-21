//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store medical store items
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[] = {
    {"Acetaminophen", 100, 2.50},
    {"Ibuprofen", 50, 3.00},
    {"Tylenol", 75, 2.75},
    {"Aspirin", 25, 2.25},
    {"Cough Syrup", 150, 4.00},
    {"Fluids", 200, 3.50}
};

// Function to search for an item
int searchItem(char *name) {
    for (int i = 0; i < 6; i++) {
        if (strcmp(name, items[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update item quantity
void updateItemQuantity(int index, int quantity) {
    items[index].quantity = quantity;
}

// Function to calculate total cost
float calculateTotalCost() {
    float totalCost = 0.0;
    for (int i = 0; i < 6; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

// Main function
int main() {
    // Search for an item
    int itemIndex = searchItem("Tylenol");
    if (itemIndex != -1) {
        printf("Item index: %d\n", itemIndex);
    }

    // Update item quantity
    updateItemQuantity(itemIndex, 10);
    printf("Updated quantity: %d\n", items[itemIndex].quantity);

    // Calculate total cost
    float totalCost = calculateTotalCost();
    printf("Total cost: %.2f\n", totalCost);

    return 0;
}