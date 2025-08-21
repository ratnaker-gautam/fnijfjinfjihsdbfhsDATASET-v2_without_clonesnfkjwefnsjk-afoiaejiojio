//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#define MAX_PRODUCTS 10
#define MAX_QUANTITY 100

typedef struct {
    char name[50];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];

void add_product(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void remove_product(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

void display_inventory() {
    printf("Product Name\tQuantity\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s\t\t%d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    char product_name[50];
    int choice, quantity;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].quantity = 0;
    }

    while (1) {
        printf("\n1. Add Product\n2. Remove Product\n3. Display Inventory\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter product name: ");
                scanf("%s", product_name);
                printf("Enter product quantity: ");
                scanf("%d", &quantity);
                add_product(product_name, quantity);
                break;
            case 2:
                printf("Enter product name to remove: ");
                scanf("%s", product_name);
                remove_product(product_name);
                break;
            case 3:
                display_inventory();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}