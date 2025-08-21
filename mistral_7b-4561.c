//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

Item inventory[MAX_ITEMS];

void displayInventory() {
    int i;
    printf("\nCurrent Inventory:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].quantity > 0) {
            printf("%d. %s - Quantity: %d, Price: %.2f\n", i + 1, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

void addItem() {
    int i;
    Item newItem;

    printf("\nEnter new item details:\n");
    printf("Name: ");
    scanf("%s", newItem.name);
    printf("Quantity: ");
    scanf("%d", &newItem.quantity);
    printf("Price: ");
    scanf("%f", &newItem.price);

    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, newItem.name) == 0) {
            inventory[i].quantity += newItem.quantity;
            printf("Item %s already exists. Quantity updated.\n", newItem.name);
            return;
        }
    }

    for (i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].quantity == 0) {
            inventory[i] = newItem;
            printf("Item added successfully.\n");
            return;
        }
    }

    printf("Inventory is full. Unable to add item.\n");
}

int main() {
    int choice;

    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i].quantity = 0;
    }

    while (1) {
        printf("\nWarehouse Management System\n");
        printf("1. Display Inventory\n");
        printf("2. Add Item\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayInventory();
                break;
            case 2:
                addItem();
                break;
            case 3:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}