//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct Product {
    char name[MAX_NAME_LENGTH + 1];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];

void addProduct(char *name, int quantity) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }

    if (i == MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        exit(1);
    }
}

void removeProduct(char *name) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].quantity > 0) {
                inventory[i].quantity--;
            } else {
                printf("Error: Product not found or out of stock.\n");
                exit(1);
            }
            break;
        }
    }

    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        exit(1);
    }
}

void displayInventory() {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    addProduct("Apple", 50);
    addProduct("Banana", 30);
    addProduct("Orange", 20);

    displayInventory();

    removeProduct("Apple");

    displayInventory();

    removeProduct("Potato");

    addProduct("Potato", 10);

    displayInventory();

    return 0;
}