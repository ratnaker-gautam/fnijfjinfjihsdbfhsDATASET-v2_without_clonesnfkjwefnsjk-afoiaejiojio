//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[100];
int inventorySize = 0;

void addProduct(Product product) {
    if (inventorySize >= 100) {
        printf("Inventory is full!\n");
        return;
    }
    inventory[inventorySize++] = product;
}

void removeProduct(char *name) {
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[inventorySize - 1];
            inventorySize--;
            return;
        }
    }
    printf("Product not found!\n");
}

void updateProduct(char *name, int quantity, float price) {
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            return;
        }
    }
    printf("Product not found!\n");
}

void printInventory() {
    int i;
    for (i = 0; i < inventorySize; i++) {
        printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    Product product1 = {"Apple", 10, 1.0};
    Product product2 = {"Orange", 20, 2.0};
    Product product3 = {"Banana", 30, 3.0};
    addProduct(product1);
    addProduct(product2);
    addProduct(product3);
    printInventory();
    removeProduct("Orange");
    printInventory();
    updateProduct("Banana", 40, 4.0);
    printInventory();
    return 0;
}