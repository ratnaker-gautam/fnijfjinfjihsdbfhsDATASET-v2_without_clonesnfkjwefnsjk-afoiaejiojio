//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the inventory
#define MAX_ITEMS 100

// Define the structure of an item in the inventory
typedef struct item {
    int item_id;
    char item_name[50];
    float item_price;
    int item_quantity;
} item;

// Define the structure of the inventory
typedef struct inventory {
    item items[MAX_ITEMS];
    int num_items;
} inventory;

// Function to initialize the inventory
void init_inventory(inventory *inv) {
    inv->num_items = 0;
}

// Function to add an item to the inventory
void add_item(inventory *inv, item *new_item) {
    if (inv->num_items < MAX_ITEMS) {
        inv->items[inv->num_items] = *new_item;
        inv->num_items++;
    } else {
        printf("Error: Inventory is full.\n");
    }
}

// Function to remove an item from the inventory
void remove_item(inventory *inv, int item_id) {
    int i;

    for (i = 0; i < inv->num_items; i++) {
        if (inv->items[i].item_id == item_id) {
            inv->items[i] = inv->items[inv->num_items - 1];
            inv->num_items--;
            break;
        }
    }
}

// Function to update the quantity of an item in the inventory
void update_quantity(inventory *inv, int item_id, int new_quantity) {
    int i;

    for (i = 0; i < inv->num_items; i++) {
        if (inv->items[i].item_id == item_id) {
            inv->items[i].item_quantity = new_quantity;
            break;
        }
    }
}

// Function to print the inventory
void print_inventory(inventory *inv) {
    int i;

    printf("Inventory:\n");

    for (i = 0; i < inv->num_items; i++) {
        printf("%d %s %.2f %d\n", inv->items[i].item_id, inv->items[i].item_name, inv->items[i].item_price, inv->items[i].item_quantity);
    }
}

// Main function
int main() {
    inventory inv;
    item new_item;
    int choice;
    int item_id;
    int new_quantity;

    // Initialize the inventory
    init_inventory(&inv);

    // Add some items to the inventory
    new_item.item_id = 1;
    strcpy(new_item.item_name, "Aspirin");
    new_item.item_price = 0.50;
    new_item.item_quantity = 100;
    add_item(&inv, &new_item);

    new_item.item_id = 2;
    strcpy(new_item.item_name, "Ibuprofen");
    new_item.item_price = 0.75;
    new_item.item_quantity = 50;
    add_item(&inv, &new_item);

    new_item.item_id = 3;
    strcpy(new_item.item_name, "Acetaminophen");
    new_item.item_price = 1.00;
    new_item.item_quantity = 25;
    add_item(&inv, &new_item);

    // Print the inventory
    print_inventory(&inv);

    // Get the user's choice
    printf("\n1. Add item\n2. Remove item\n3. Update quantity\n4. Print inventory\n5. Quit\n\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the user's choice
    switch (choice) {
        case 1:
            // Add an item to the inventory
            printf("Enter the item ID: ");
            scanf("%d", &new_item.item_id);
            printf("Enter the item name: ");
            scanf("%s", new_item.item_name);
            printf("Enter the item price: ");
            scanf("%f", &new_item.item_price);
            printf("Enter the item quantity: ");
            scanf("%d", &new_item.item_quantity);
            add_item(&inv, &new_item);
            break;
        case 2:
            // Remove an item from the inventory
            printf("Enter the item ID: ");
            scanf("%d", &item_id);
            remove_item(&inv, item_id);
            break;
        case 3:
            // Update the quantity of an item in the inventory
            printf("Enter the item ID: ");
            scanf("%d", &item_id);
            printf("Enter the new quantity: ");
            scanf("%d", &new_quantity);
            update_quantity(&inv, item_id, new_quantity);
            break;
        case 4:
            // Print the inventory
            print_inventory(&inv);
            break;
        case 5:
            // Quit
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}