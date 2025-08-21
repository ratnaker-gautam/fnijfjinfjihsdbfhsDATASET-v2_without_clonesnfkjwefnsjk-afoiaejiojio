//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCT_NAME_LENGTH 100
#define MAX_PRODUCT_PRICE 10000

#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char productName[MAX_PRODUCT_NAME_LENGTH];
    int productPrice;
    int productQuantity;
} Product;

typedef struct {
    Product* products;
    int numProducts;
    int capacity;
} Inventory;

Inventory createInventory(int capacity) {
    Inventory inventory;
    inventory.capacity = capacity;
    inventory.products = (Product*)malloc(sizeof(Product) * capacity);
    inventory.numProducts = 0;
    return inventory;
}

void addProductToInventory(Inventory* inventory, const char* productName, int productPrice, int productQuantity) {
    if (inventory->numProducts >= inventory->capacity) {
        fprintf(stderr, "Inventory is full.\n");
        return;
    }
    Product product;
    strncpy(product.productName, productName, MAX_PRODUCT_NAME_LENGTH);
    product.productPrice = productPrice;
    product.productQuantity = productQuantity;
    inventory->products[inventory->numProducts] = product;
    inventory->numProducts++;
}

void displayInventory(Inventory inventory) {
    for (int i = 0; i < inventory.numProducts; i++) {
        printf("%s: %d @ $%.2f each\n", inventory.products[i].productName, inventory.products[i].productQuantity, inventory.products[i].productPrice);
    }
}

int main() {
    Inventory inventory = createInventory(10);
    addProductToInventory(&inventory, "Apple", 0.99, 1000);
    addProductToInventory(&inventory, "Banana", 0.50, 500);
    addProductToInventory(&inventory, "Orange", 0.75, 800);
    addProductToInventory(&inventory, "Grape", 1.25, 600);
    addProductToInventory(&inventory, "Mango", 1.50, 400);
    displayInventory(inventory);

    return 0;
}