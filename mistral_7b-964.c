//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int count;
} Inventory;

void initInventory(Inventory* inventory) {
    inventory->count = 0;
}

int addProduct(Inventory* inventory, const char* name, int quantity) {
    if (inventory->count >= MAX_PRODUCTS) {
        printf("Error: Max number of products reached\n");
        return -1;
    }

    strcpy(inventory->products[inventory->count].name, name);
    inventory->products[inventory->count].quantity = quantity;
    inventory->count++;

    return 0;
}

int adjustQuantity(Inventory* inventory, const char* name, int delta) {
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            inventory->products[i].quantity += delta;
            if (inventory->products[i].quantity < 0) {
                printf("Error: Negative quantity\n");
                return -1;
            }
            return 0;
        }
    }

    printf("Error: Product not found\n");
    return -1;
}

void printInventory(const Inventory* inventory) {
    printf("\nProduct Inventory:\n");
    for (int i = 0; i < inventory->count; i++) {
        printf("%s: %d\n", inventory->products[i].name, inventory->products[i].quantity);
    }
}

int main() {
    Inventory inv;
    initInventory(&inv);

    addProduct(&inv, "Apple", 50);
    addProduct(&inv, "Banana", 30);
    addProduct(&inv, "Orange", 20);

    printInventory(&inv);

    adjustQuantity(&inv, "Apple", 10);
    adjustQuantity(&inv, "Banana", -5);

    printInventory(&inv);

    return 0;
}