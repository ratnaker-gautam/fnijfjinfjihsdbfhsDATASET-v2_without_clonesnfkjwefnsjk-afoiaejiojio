//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10
#define MAX_QUANTITY_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
    char quantity[MAX_QUANTITY_LEN];
} Product;

typedef struct {
    int id;
    Product products[MAX_PRODUCTS];
} Inventory;

void initInventory(Inventory* inv) {
    inv->id = 0;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(inv->products[i].name, "");
        strcpy(inv->products[i].price, "");
        strcpy(inv->products[i].quantity, "");
    }
}

void addProduct(Inventory* inv, char* name, char* price, char* quantity) {
    if (inv->id >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inv->products[inv->id].name, name);
    strcpy(inv->products[inv->id].price, price);
    strcpy(inv->products[inv->id].quantity, quantity);
    inv->id++;
}

void displayInventory(Inventory* inv) {
    for (int i = 0; i < inv->id; i++) {
        printf("Product %d:\n", i + 1);
        printf("Name: %s\n", inv->products[i].name);
        printf("Price: %s\n", inv->products[i].price);
        printf("Quantity: %s\n", inv->products[i].quantity);
        printf("\n");
    }
}

int main() {
    Inventory inv;
    initInventory(&inv);

    char name[MAX_NAME_LEN], price[MAX_PRICE_LEN], quantity[MAX_QUANTITY_LEN];
    printf("Enter product name: ");
    fgets(name, sizeof(name), stdin);
    printf("Enter product price: ");
    fgets(price, sizeof(price), stdin);
    printf("Enter product quantity: ");
    fgets(quantity, sizeof(quantity), stdin);

    addProduct(&inv, name, price, quantity);

    displayInventory(&inv);

    return 0;
}