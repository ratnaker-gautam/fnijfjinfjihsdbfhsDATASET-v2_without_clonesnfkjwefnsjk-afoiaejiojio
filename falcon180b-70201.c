//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

void addProduct(Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            printf("Added %d units of %s.\n", quantity, name);
            return;
        }
    }

    if (numProducts >= MAX_PRODUCTS) {
        printf("Sorry, we cannot add any more products.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    printf("Added %d units of %s.\n", quantity, name);
    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            if (products[i].quantity >= quantity) {
                products[i].quantity -= quantity;
                printf("Removed %d units of %s.\n", quantity, name);
            } else {
                printf("Sorry, we do not have enough units of %s.\n", name);
            }
            return;
        }
    }

    printf("Sorry, we do not have any units of %s.\n", name);
}

void viewInventory(Product* products, int numProducts) {
    printf("Current Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d units\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(inventory, numProducts, "Apples", 50);
    addProduct(inventory, numProducts, "Oranges", 25);
    viewInventory(inventory, numProducts);

    removeProduct(inventory, numProducts, "Apples", 10);
    viewInventory(inventory, numProducts);

    addProduct(inventory, numProducts, "Bananas", 75);
    viewInventory(inventory, numProducts);

    return 0;
}