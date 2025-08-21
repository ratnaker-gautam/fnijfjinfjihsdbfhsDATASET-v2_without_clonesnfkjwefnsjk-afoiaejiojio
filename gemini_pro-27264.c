//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the inventory
#define MAX_ITEMS 100

// Define the structure of an inventory item
typedef struct {
    char name[50];
    int quantity;
    float price;
} InventoryItem;

// Declare the inventory array
InventoryItem inventory[MAX_ITEMS];

// Declare the number of items in the inventory
int numItems = 0;

// Function to add an item to the inventory
void addItem(char* name, int quantity, float price) {
    // Check if the inventory is full
    if (numItems == MAX_ITEMS) {
        printf("Error: The inventory is full.\n");
        return;
    }

    // Add the item to the inventory
    strcpy(inventory[numItems].name, name);
    inventory[numItems].quantity = quantity;
    inventory[numItems].price = price;

    // Increment the number of items in the inventory
    numItems++;
}

// Function to remove an item from the inventory
void removeItem(char* name) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: The item was not found in the inventory.\n");
        return;
    }

    // Remove the item from the inventory
    for (int i = index; i < numItems - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    // Decrement the number of items in the inventory
    numItems--;
}

// Function to update the quantity of an item in the inventory
void updateQuantity(char* name, int quantity) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: The item was not found in the inventory.\n");
        return;
    }

    // Update the quantity of the item
    inventory[index].quantity = quantity;
}

// Function to print the inventory
void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to get the total value of the inventory
float getTotalValue() {
    float totalValue = 0;
    for (int i = 0; i < numItems; i++) {
        totalValue += inventory[i].quantity * inventory[i].price;
    }
    return totalValue;
}

// Function to main menu and handle user input
void mainMenu() {
    int choice;
    char name[50];
    int quantity;
    float price;

    while (1) {
        printf("\nMedical Store Management System\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Update quantity\n");
        printf("4. Print inventory\n");
        printf("5. Get total value of inventory\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the item: ");
                scanf("%s", name);
                printf("Enter the quantity of the item: ");
                scanf("%d", &quantity);
                printf("Enter the price of the item: ");
                scanf("%f", &price);
                addItem(name, quantity, price);
                break;
            case 2:
                printf("Enter the name of the item to remove: ");
                scanf("%s", name);
                removeItem(name);
                break;
            case 3:
                printf("Enter the name of the item to update: ");
                scanf("%s", name);
                printf("Enter the new quantity of the item: ");
                scanf("%d", &quantity);
                updateQuantity(name, quantity);
                break;
            case 4:
                printInventory();
                break;
            case 5:
                printf("Total value of inventory: %.2f\n", getTotalValue());
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}

int main() {
    // Add some items to the inventory
    addItem("Aspirin", 100, 0.50);
    addItem("Ibuprofen", 50, 0.75);
    addItem("Acetaminophen", 25, 0.25);

    // Print the inventory
    printInventory();

    // Get the total value of the inventory
    printf("Total value of inventory: %.2f\n", getTotalValue());

    // Start the main menu
    mainMenu();

    return 0;
}