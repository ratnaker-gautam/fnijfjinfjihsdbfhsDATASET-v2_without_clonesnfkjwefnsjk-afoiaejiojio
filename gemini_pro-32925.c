//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Warehouse data
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Warehouse database
Item items[] = {
    {"Apples", 100, 1.50},
    {"Bananas", 50, 2.00},
    {"Oranges", 75, 3.00},
    {"Grapes", 25, 4.00},
    {"Tomatoes", 50, 1.00},
};

const int num_items = sizeof(items) / sizeof(Item);

// Main menu
int main() {
    while (1) {
        printf("\nWarehouse Management System\n");
        printf("--------------------------\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Update item\n");
        printf("4. Search item\n");
        printf("5. List items\n");
        printf("6. Exit\n");
        printf("--------------------------\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_item();
                break;
            case 2:
                remove_item();
                break;
            case 3:
                update_item();
                break;
            case 4:
                search_item();
                break;
            case 5:
                list_items();
                break;
            case 6:
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Add item
void add_item() {
    Item item;
    printf("Enter item name: ");
    scanf("%s", item.name);
    printf("Enter item quantity: ");
    scanf("%d", &item.quantity);
    printf("Enter item price: ");
    scanf("%f", &item.price);

    // Find a free slot in the database
    int i;
    for (i = 0; i < num_items; i++) {
        if (items[i].name[0] == '\0') {
            break;
        }
    }

    // Add the item to the database
    if (i < num_items) {
        items[i] = item;
        printf("Item added successfully.\n");
    } else {
        printf("Database is full. Cannot add item.\n");
    }
}

// Remove item
void remove_item() {
    char name[50];
    printf("Enter item name: ");
    scanf("%s", name);

    // Find the item in the database
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            break;
        }
    }

    // Remove the item from the database
    if (i < num_items) {
        items[i] = items[num_items - 1];
        items[num_items - 1].name[0] = '\0';
        printf("Item removed successfully.\n");
    } else {
        printf("Item not found.\n");
    }
}

// Update item
void update_item() {
    char name[50];
    printf("Enter item name: ");
    scanf("%s", name);

    // Find the item in the database
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            break;
        }
    }

    // Update the item's information
    if (i < num_items) {
        printf("Enter new item quantity: ");
        scanf("%d", &items[i].quantity);
        printf("Enter new item price: ");
        scanf("%f", &items[i].price);
        printf("Item updated successfully.\n");
    } else {
        printf("Item not found.\n");
    }
}

// Search item
void search_item() {
    char name[50];
    printf("Enter item name: ");
    scanf("%s", name);

    // Find the item in the database
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            break;
        }
    }

    // Display the item's information
    if (i < num_items) {
        printf("Item found:\n");
        printf("Name: %s\n", items[i].name);
        printf("Quantity: %d\n", items[i].quantity);
        printf("Price: %f\n", items[i].price);
    } else {
        printf("Item not found.\n");
    }
}

// List items
void list_items() {
    printf("Items in the database:\n");
    printf("--------------------------\n");
    for (int i = 0; i < num_items; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s\t%d\t%f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("--------------------------\n");
}