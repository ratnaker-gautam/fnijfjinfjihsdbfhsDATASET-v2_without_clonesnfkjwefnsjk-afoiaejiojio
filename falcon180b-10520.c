//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, int quantity, double price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < numProducts - 1; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
                products[j].price = products[j + 1].price;
            }
            numProducts--;
            return;
        }
    }
}

void printInventory(Product* products, int numProducts) {
    printf("Product Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(inventory, numProducts, "Apples", 50, 0.50);
    addProduct(inventory, numProducts, "Oranges", 25, 0.75);
    addProduct(inventory, numProducts, "Bananas", 75, 0.25);

    printInventory(inventory, numProducts);

    removeProduct(inventory, numProducts, "Apples");

    printInventory(inventory, numProducts);

    return 0;
}