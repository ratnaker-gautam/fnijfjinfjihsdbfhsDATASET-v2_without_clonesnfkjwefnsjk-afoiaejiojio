//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct Product {
    char name[MAX_NAME_LENGTH];
    int stock;
} Product;

Product inventory[MAX_PRODUCTS];

void add_product(char *name, int initial_stock) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = initial_stock;
            break;
        }
    }
}

void display_inventory() {
    printf("Current inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s: %d units\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    add_product("Apple", 10);
    add_product("Banana", 5);
    add_product("Orange", 3);
    add_product("Grapes", 7);

    display_inventory();

    int choice;
    char name[MAX_NAME_LENGTH];
    int quantity;

    while (1) {
        printf("\n1. Add product\n2. Display inventory\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter initial stock: ");
                scanf("%d", &quantity);
                add_product(name, quantity);
                break;
            case 2:
                display_inventory();
                break;
            case 3:
                printf("Thank you for using our inventory system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}