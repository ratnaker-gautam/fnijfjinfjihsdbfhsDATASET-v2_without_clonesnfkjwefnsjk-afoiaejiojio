//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

// Product structure definition
typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
} Product;

// Function to initialize product array with default values
void initProducts(Product products[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "Unknown Product");
        products[i].stock = 0;
    }
}

// Function to add a new product to the inventory
void addProduct(Product products[], char name[], int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].stock == 0) {
            strcpy(products[i].name, name);
            products[i].stock = quantity;
            break;
        }
    }
}

// Function to update the stock of a product
void updateStock(Product products[], char name[], int delta) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].stock += delta;
            break;
        }
    }
}

// Function to search a product by name and return its index
int searchProduct(Product products[], char name[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the entire inventory
void printInventory(Product products[]) {
    printf("Product Name\tStock\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        printf("%s\t%d\n", products[i].name, products[i].stock);
    }
}

int main() {
    Product inventory[MAX_PRODUCTS];
    initProducts(inventory);

    addProduct(inventory, "Laptop", 5);
    addProduct(inventory, "Monitor", 3);
    addProduct(inventory, "Keyboard", 2);

    updateStock(inventory, "Laptop", 2);

    int index = searchProduct(inventory, "Monitor");
    if (index != -1) {
        updateStock(inventory, "Monitor", 1);
    }

    printInventory(inventory);

    return 0;
}