//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_PRICE 1000000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Product;

void addProduct(Product* inventory, int numProducts, char* name, char* description, int quantity, double price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    for (int i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            printf("Error: Product %s already exists.\n", name);
            return;
        }
    }

    strcpy(inventory[numProducts].name, name);
    strcpy(inventory[numProducts].description, description);
    inventory[numProducts].quantity = quantity;
    inventory[numProducts].price = price;

    numProducts++;
}

void removeProduct(Product* inventory, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < numProducts - 1; j++) {
                strcpy(inventory[j].name, inventory[j + 1].name);
                strcpy(inventory[j].description, inventory[j + 1].description);
                inventory[j].quantity = inventory[j + 1].quantity;
                inventory[j].price = inventory[j + 1].price;
            }

            numProducts--;
            break;
        }
    }
}

void displayProducts(Product* inventory, int numProducts) {
    printf("Product Inventory:\n");
    printf("===================\n");

    for (int i = 0; i < numProducts; i++) {
        printf("%-20s %-40s %10d %10.2f\n", inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(inventory, numProducts, "Example Product", "This is an example product.", 100, 9.99);
    addProduct(inventory, numProducts, "Another Product", "This is another product.", 50, 19.99);

    displayProducts(inventory, numProducts);

    removeProduct(inventory, numProducts, "Another Product");

    displayProducts(inventory, numProducts);

    return 0;
}