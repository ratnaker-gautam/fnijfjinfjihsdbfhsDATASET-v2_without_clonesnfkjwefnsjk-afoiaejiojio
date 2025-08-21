//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define structure for medical store items
typedef struct {
    char name[50];
    char supplier[50];
    int quantity;
    float price;
} item;

// Function to add a new item to the inventory
void addItem(item inventory[], int size, int *index, char *name, char *supplier, int quantity, float price) {
    // Check if inventory is full
    if (*index >= size) {
        printf("Inventory is full!\n");
        return;
    }

    // Add new item to the inventory
    strcpy(inventory[*index].name, name);
    strcpy(inventory[*index].supplier, supplier);
    inventory[*index].quantity = quantity;
    inventory[*index].price = price;

    // Increment index
    (*index)++;
}

// Function to display the inventory
void displayInventory(item inventory[], int size, int index) {
    printf("Inventory:\n");
    for (int i = 0; i < index; i++) {
        printf("%s - %s - %d - %.2f\n", inventory[i].name, inventory[i].supplier, inventory[i].quantity, inventory[i].price);
    }
}

// Function to search for an item in the inventory
int searchItem(item inventory[], int size, char *name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of an item in the inventory
void updateQuantity(item inventory[], int size, int index, int quantity) {
    inventory[index].quantity += quantity;
}

// Function to calculate the total cost of items in the inventory
float calculateTotalCost(item inventory[], int size) {
    float totalCost = 0.0;
    for (int i = 0; i < size; i++) {
        totalCost += inventory[i].price * inventory[i].quantity;
    }
    return totalCost;
}

// Main function
int main() {
    item inventory[100];
    int index = 0;

    // Add items to the inventory
    addItem(inventory, 100, &index, "Paracetamol", "GlaxoSmithKline", 200, 0.50);
    addItem(inventory, 100, &index, "Ibuprofen", "Pfizer", 150, 0.75);
    addItem(inventory, 100, &index, "Aspirin", "Bayer", 100, 0.25);

    // Display inventory
    displayInventory(inventory, 100, index);

    // Search for an item
    int itemIndex = searchItem(inventory, 100, "Ibuprofen");
    if (itemIndex!= -1) {
        printf("Item found at index %d\n", itemIndex);
    } else {
        printf("Item not found!\n");
    }

    // Update quantity of an item
    updateQuantity(inventory, 100, 1, 50);

    // Display updated inventory
    displayInventory(inventory, 100, index);

    // Calculate total cost of items in the inventory
    float totalCost = calculateTotalCost(inventory, 100);
    printf("Total cost of items: $%.2f\n", totalCost);

    return 0;
}