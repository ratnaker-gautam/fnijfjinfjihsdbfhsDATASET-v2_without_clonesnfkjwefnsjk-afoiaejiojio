//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

void initializeInventory(Inventory *inv) {
    inv->num_products = 0;
}

int addProduct(Inventory *inv, const char *name, float price, int quantity) {
    if (inv->num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return 0;
    }

    strcpy(inv->products[inv->num_products].name, name);
    inv->products[inv->num_products].price = price;
    inv->products[inv->num_products].quantity = quantity;

    inv->num_products++;

    return 1;
}

void displayInventory(const Inventory *inv) {
    for (int i = 0; i < inv->num_products; i++) {
        printf("%d. %s - $%.2f - %d\n", i + 1, inv->products[i].name, inv->products[i].price, inv->products[i].quantity);
    }
}

int main() {
    Inventory inv;
    initializeInventory(&inv);

    addProduct(&inv, "Aspirin", 0.25, 50);
    addProduct(&inv, "Bandages", 1.50, 30);
    addProduct(&inv, "Ibuprofen", 0.50, 75);

    displayInventory(&inv);

    while (1) {
        int choice;
        printf("\nEnter the number of the product you'd like to purchase or 0 to exit: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > inv.num_products) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        int quantity;
        printf("Enter the quantity you'd like to purchase: ");
        scanf("%d", &quantity);

        if (inv.products[choice - 1].quantity < quantity) {
            printf("Insufficient quantity.\n");
            continue;
        }

        float cost = inv.products[choice - 1].price * quantity;
        printf("Total cost: $%.2f\n", cost);

        inv.products[choice - 1].quantity -= quantity;
    }

    return 0;
}