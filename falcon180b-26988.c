//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define structure for a medicine
typedef struct {
    char name[50];
    char description[100];
    float price;
    int quantity;
} Medicine;

// Function to add a medicine to the inventory
void addMedicine(Medicine* inventory, int size, int count, char name[50], char description[100], float price, int quantity) {
    if (count >= size) {
        printf("Inventory is full. Cannot add medicine.\n");
        return;
    }

    strcpy(inventory[count].name, name);
    strcpy(inventory[count].description, description);
    inventory[count].price = price;
    inventory[count].quantity = quantity;

    printf("Medicine added to inventory.\n");
}

// Function to display the inventory
void displayInventory(Medicine* inventory, int size, int count) {
    printf("Inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s - $%.2f - %d units\n", i+1, inventory[i].name, inventory[i].description, inventory[i].price, inventory[i].quantity);
    }
}

// Function to search for a medicine in the inventory
int searchMedicine(Medicine* inventory, int size, int count, char name[50]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to update the quantity of a medicine in the inventory
void updateQuantity(Medicine* inventory, int size, int count, int index, int quantity) {
    if (index >= 0 && index < count) {
        inventory[index].quantity += quantity;
        printf("Quantity of %s updated.\n", inventory[index].name);
    } else {
        printf("Medicine not found.\n");
    }
}

// Function to purchase a medicine from the inventory
void purchaseMedicine(Medicine* inventory, int size, int count, char name[50], int quantity) {
    int index = searchMedicine(inventory, size, count, name);

    if (index >= 0) {
        if (inventory[index].quantity >= quantity) {
            inventory[index].quantity -= quantity;
            printf("%d units of %s purchased.\n", quantity, inventory[index].name);
        } else {
            printf("Insufficient quantity of %s.\n", inventory[index].name);
        }
    } else {
        printf("Medicine not found.\n");
    }
}

int main() {
    Medicine inventory[100];
    int size = 0;

    // Add some medicines to the inventory
    addMedicine(inventory, 100, size, "Paracetamol", "Pain reliever", 0.50, 50);
    addMedicine(inventory, 100, size, "Ibuprofen", "Anti-inflammatory drug", 0.75, 30);
    addMedicine(inventory, 100, size, "Amoxicillin", "Antibiotic", 1.50, 20);

    // Display the inventory
    displayInventory(inventory, 100, size);

    // Search for a medicine
    int index = searchMedicine(inventory, 100, size, "Paracetamol");
    if (index >= 0) {
        updateQuantity(inventory, 100, size, index, 10);
    }

    // Purchase a medicine
    purchaseMedicine(inventory, 100, size, "Ibuprofen", 15);

    return 0;
}