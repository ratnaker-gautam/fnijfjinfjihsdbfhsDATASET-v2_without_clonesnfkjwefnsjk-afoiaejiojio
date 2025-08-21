//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the inventory
#define MAX_ITEMS 100

// Define the structure of an inventory item
typedef struct item {
    char name[50];
    int quantity;
    float price;
} item;

// Create an array of items to represent the inventory
item inventory[MAX_ITEMS];

// Initialize the inventory with some sample data
void initialize_inventory() {
    strcpy(inventory[0].name, "Aspirin");
    inventory[0].quantity = 100;
    inventory[0].price = 0.50;

    strcpy(inventory[1].name, "Ibuprofen");
    inventory[1].quantity = 50;
    inventory[1].price = 0.75;

    strcpy(inventory[2].name, "Acetaminophen");
    inventory[2].quantity = 25;
    inventory[2].price = 1.00;
}

// Add a new item to the inventory
void add_item() {
    // Get the item's name, quantity, and price from the user
    char name[50];
    int quantity;
    float price;
    printf("Enter the item's name: ");
    scanf("%s", name);
    printf("Enter the item's quantity: ");
    scanf("%d", &quantity);
    printf("Enter the item's price: ");
    scanf("%f", &price);

    // Find an empty slot in the inventory array
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, then the inventory is full
    if (i == MAX_ITEMS) {
        printf("The inventory is full. Cannot add new item.\n");
        return;
    }

    // Add the item to the inventory
    strcpy(inventory[i].name, name);
    inventory[i].quantity = quantity;
    inventory[i].price = price;

    printf("Item added successfully.\n");
}

// Remove an item from the inventory
void remove_item() {
    // Get the item's name from the user
    char name[50];
    printf("Enter the item's name: ");
    scanf("%s", name);

    // Find the item in the inventory array
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the item is not found, then it is not in the inventory
    if (i == MAX_ITEMS) {
        printf("Item not found in inventory.\n");
        return;
    }

    // Remove the item from the inventory
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;

    printf("Item removed successfully.\n");
}

// Update the quantity of an item in the inventory
void update_quantity() {
    // Get the item's name and new quantity from the user
    char name[50];
    int new_quantity;
    printf("Enter the item's name: ");
    scanf("%s", name);
    printf("Enter the item's new quantity: ");
    scanf("%d", &new_quantity);

    // Find the item in the inventory array
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the item is not found, then it is not in the inventory
    if (i == MAX_ITEMS) {
        printf("Item not found in inventory.\n");
        return;
    }

    // Update the item's quantity
    inventory[i].quantity = new_quantity;

    printf("Item's quantity updated successfully.\n");
}

// Print the inventory
void print_inventory() {
    // Print the header
    printf("--------------------------------------------------------------------------------\n");
    printf("| Name | Quantity | Price | Total Value |\n");
    printf("--------------------------------------------------------------------------------\n");

    // Print each item in the inventory
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("| %-20s | %-8d | %-6.2f | %-12.2f |\n", inventory[i].name, inventory[i].quantity, inventory[i].price, inventory[i].quantity * inventory[i].price);
        }
    }

    // Print the footer
    printf("--------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Print the inventory
    print_inventory();

    // Get the user's choice
    int choice;
    do {
        printf("--------------------------------------------------------------------------------\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Update quantity\n");
        printf("4. Print inventory\n");
        printf("5. Quit\n");
        printf("--------------------------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_item();
                break;
            case 2:
                remove_item();
                break;
            case 3:
                update_quantity();
                break;
            case 4:
                print_inventory();
                break;
            case 5:
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}