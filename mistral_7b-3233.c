//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTS 100
#define MAX_QUANTITY 50

typedef struct Product {
    char name[50];
    int stock;
} Product;

Product inventory[MAX_PRODUCTS];

void addProduct(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = quantity;
            break;
        }
    }
}

void removeProduct(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].stock >= quantity) {
                inventory[i].stock -= quantity;
                break;
            } else {
                printf("Insufficient stock for product %s.\n", name);
                return;
            }
        }
    }

    printf("Product %s not found in inventory.\n", name);
}

void displayInventory() {
    printf("Current Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    int choice;
    char name[50];
    int quantity, action;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].stock = 0;
    }

    while (true) {
        printf("\n1. Add Product\n2. Remove Product\n3. Display Inventory\n4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                addProduct(name, quantity);
                break;
            case 2:
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter quantity to remove: ");
                scanf("%d", &quantity);
                removeProduct(name, quantity);
                break;
            case 3:
                displayInventory();
                break;
            case 4:
                printf("Quitting...\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}