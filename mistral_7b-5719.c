//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#define MAX_PRODUCTS 100
#define MAX_QUANTITY 999

typedef struct Product {
    int id;
    char name[50];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];

void addProduct(int id, const char* name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].id == -1) {
            inventory[i].id = id;
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

int getProductId(const char* name) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (strcmp(inventory[i].name, name) == 0) {
            return inventory[i].id;
        }
    }
    return -1;
}

void modifyQuantity(int id, int quantityChange) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].id == id) {
            inventory[i].quantity += quantityChange;
            if (inventory[i].quantity < 0) {
                inventory[i].quantity = 0;
                printf("Error: Negative quantity.\n");
            }
            break;
        }
    }
}

void printInventory() {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].id != -1) {
            printf("%d: %s - %d units\n", inventory[i].id, inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    // Initialize inventory with some products
    addProduct(-1, "Apple", 10);
    addProduct(-1, "Banana", 5);
    addProduct(-1, "Orange", 3);

    int idApple, idBanana, idOrange;

    idApple = getProductId("Apple");
    idBanana = getProductId("Banana");
    idOrange = getProductId("Orange");

    // Modify quantities
    modifyQuantity(idApple, 2);
    modifyQuantity(idBanana, 3);
    modifyQuantity(idOrange, -2);

    // Print inventory
    printInventory();

    return 0;
}