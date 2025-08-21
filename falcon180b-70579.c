//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a medicine
typedef struct {
    char name[50];
    float price;
    int quantity;
} Medicine;

// Function to add a new medicine to the inventory
void addMedicine(Medicine inventory[], int size, int *currentSize, char name[], float price, int quantity) {
    // Check if there is enough space in the inventory
    if (*currentSize == size) {
        printf("Inventory is full. Cannot add medicine.\n");
        return;
    }

    // Add the new medicine to the inventory
    strcpy(inventory[*currentSize].name, name);
    inventory[*currentSize].price = price;
    inventory[*currentSize].quantity = quantity;

    // Increment the current size of the inventory
    (*currentSize)++;
}

// Function to update the quantity of a medicine in the inventory
void updateMedicineQuantity(Medicine inventory[], int size, int *currentSize, char name[], int quantity) {
    // Search for the medicine in the inventory
    int i;
    for (i = 0; i < *currentSize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Update the quantity of the medicine
            inventory[i].quantity += quantity;
            printf("Quantity of %s updated successfully.\n", name);
            return;
        }
    }

    // Medicine not found in the inventory
    printf("%s not found in the inventory.\n", name);
}

// Function to display the current inventory
void displayInventory(Medicine inventory[], int size, int currentSize) {
    printf("\nCurrent Inventory:\n");
    printf("-------------------\n");
    printf("Name\t\tPrice\tQuantity\n");

    int i;
    for (i = 0; i < currentSize; i++) {
        printf("%s\t%.2f\t%d\n", inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the inventory
    Medicine inventory[100];
    int currentSize = 0;

    // Add some medicines to the inventory
    addMedicine(inventory, 100, &currentSize, "Paracetamol", 10.00, 50);
    addMedicine(inventory, 100, &currentSize, "Ibuprofen", 15.00, 30);

    // Display the current inventory
    displayInventory(inventory, 100, currentSize);

    // Update the quantity of a medicine
    updateMedicineQuantity(inventory, 100, &currentSize, "Ibuprofen", 20);

    // Display the updated inventory
    displayInventory(inventory, 100, currentSize);

    return 0;
}