//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    char name[100];
    int price;
    int quantity;
};

struct Product inventory[100];

void addProduct(struct Product product) {
    int i;
    for (i = 0; i < 100; i++) {
        if (inventory[i].name[0] == '\0') {
            inventory[i] = product;
            break;
        }
    }
}

void removeProduct(char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].name[0] = '\0';
            break;
        }
    }
}

void printInventory() {
    int i;
    for (i = 0; i < 100; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("%s: %d (%d)\n", inventory[i].name, inventory[i].price, inventory[i].quantity);
        }
    }
}

int main() {
    struct Product product1 = {"Apple", 10, 10};
    struct Product product2 = {"Orange", 20, 20};
    struct Product product3 = {"Banana", 30, 30};

    addProduct(product1);
    addProduct(product2);
    addProduct(product3);

    printInventory();

    removeProduct("Apple");

    printInventory();

    return 0;
}