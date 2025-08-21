//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the struct for the product
typedef struct product {
    char name[50];
    int price;
    int quantity;
} Product;

// Define the struct for the inventory
typedef struct inventory {
    Product products[100];
    int num_products;
} Inventory;

// Function to initialize the inventory
void initInventory(Inventory *inv) {
    inv->num_products = 0;
    for (int i = 0; i < 100; i++) {
        inv->products[i].price = 0;
        inv->products[i].quantity = 0;
    }
}

// Function to add a product to the inventory
void addProduct(Inventory *inv, char name[], int price, int quantity) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].price = price;
            inv->products[i].quantity += quantity;
            return;
        }
    }
    inv->products[inv->num_products].name[0] = '\0';
    strcpy(inv->products[inv->num_products].name, name);
    inv->products[inv->num_products].price = price;
    inv->products[inv->num_products].quantity = quantity;
    inv->num_products++;
}

// Function to remove a product from the inventory
void removeProduct(Inventory *inv, char name[]) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].name[0] = '\0';
            inv->products[i].price = 0;
            inv->products[i].quantity = 0;
            for (int j = i; j < inv->num_products - 1; j++) {
                inv->products[j] = inv->products[j + 1];
            }
            inv->num_products--;
            return;
        }
    }
}

// Function to print the inventory
void printInventory(Inventory inv) {
    printf("Product\tPrice\tQuantity\n");
    for (int i = 0; i < inv.num_products; i++) {
        printf("%s\t%d\t%d\n", inv.products[i].name, inv.products[i].price, inv.products[i].quantity);
    }
}

// Main function
int main() {
    Inventory inv;
    initInventory(&inv);
    addProduct(&inv, "Apples", 100, 10);
    addProduct(&inv, "Bananas", 50, 5);
    addProduct(&inv, "Oranges", 75, 8);
    printInventory(inv);
    removeProduct(&inv, "Bananas");
    printInventory(inv);
    return 0;
}