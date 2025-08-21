//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10
#define MAX_QUANTITY_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
    int quantity;
} product;

void addProduct(product* inventory, int numProducts, char* name, char* price, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            printf("Error: Product already exists.\n");
            return;
        }
    }

    strcpy(inventory[numProducts].name, name);
    strcpy(inventory[numProducts].price, price);
    inventory[numProducts].quantity = quantity;

    numProducts++;
}

void removeProduct(product* inventory, int numProducts, char* name) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].name[0] = '\0';
            inventory[i].price[0] = '\0';
            inventory[i].quantity = 0;
            numProducts--;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void updateProduct(product* inventory, int numProducts, char* name, char* price, int quantity) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            strcpy(inventory[i].price, price);
            inventory[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void displayInventory(product* inventory, int numProducts) {
    printf("Product Inventory:\n");
    printf("--------------------\n");

    printf("Name\tPrice\tQuantity\n");

    int i;
    for (i = 0; i < numProducts; i++) {
        if (inventory[i].name[0] == '\0') {
            continue;
        }

        printf("%s\t%s\t%d\n", inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
}

int main() {
    product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(inventory, numProducts, "Apple", "0.50", 10);
    addProduct(inventory, numProducts, "Banana", "0.25", 20);
    addProduct(inventory, numProducts, "Cherry", "0.75", 5);

    displayInventory(inventory, numProducts);

    removeProduct(inventory, numProducts, "Banana");

    displayInventory(inventory, numProducts);

    updateProduct(inventory, numProducts, "Apple", "0.75", 5);

    displayInventory(inventory, numProducts);

    return 0;
}