//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

struct Product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

struct Product inventory[MAX_PRODUCTS];

void initInventory(struct Product inventory[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(inventory[i].name, "Empty");
        inventory[i].quantity = 0;
    }
}

void addProduct(struct Product inventory[], char name[], int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, "Empty") == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void removeProduct(struct Product inventory[], char name[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            strcpy(inventory[i].name, "Empty");
            break;
        }
    }
}

void displayInventory(struct Product inventory[]) {
    printf("\n---------------CureAllStore Inventory---------------");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, "Empty") != 0) {
            printf("\n%s: %d", inventory[i].name, inventory[i].quantity);
        }
    }
}

void main() {
    char name[MAX_NAME_LENGTH];
    int quantity, choice;

    initInventory(inventory);

    printf("\n---------------Welcome to CureAllStore---------------");

    while (1) {
        printf("\n1. Add Product\n2. Remove Product\n3. Display Inventory\n4. Exit");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEnter product name: ");
                scanf("%s", name);
                printf("\nEnter product quantity: ");
                scanf("%d", &quantity);
                addProduct(inventory, name, quantity);
                break;
            case 2:
                printf("\nEnter product name: ");
                scanf("%s", name);
                removeProduct(inventory, name);
                break;
            case 3:
                displayInventory(inventory);
                break;
            case 4:
                exit(0);
                break;
            default:
                printf("\nInvalid option, please try again.");
                break;
        }
    }
}