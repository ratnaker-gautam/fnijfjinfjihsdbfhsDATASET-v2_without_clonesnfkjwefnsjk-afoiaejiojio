//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
    float price;
} Product;

void initialize_inventory(Product inventory[MAX_PRODUCTS]);
void add_product(Product inventory[], char name[], int stock, float price);
void print_inventory(Product inventory[]);

int main() {
    Product my_inventory[MAX_PRODUCTS];
    initialize_inventory(my_inventory);

    add_product(my_inventory, "Apple", 10, 0.5);
    add_product(my_inventory, "Banana", 15, 0.3);
    add_product(my_inventory, "Orange", 7, 0.6);

    print_inventory(my_inventory);

    return 0;
}

void initialize_inventory(Product inventory[]) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(inventory[i].name, "");
        inventory[i].stock = 0;
        inventory[i].price = 0.0;
    }
}

void add_product(Product inventory[], char name[], int stock, float price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strlen(inventory[i].name) == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = stock;
            inventory[i].price = price;
            break;
        }
    }
}

void print_inventory(Product inventory[]) {
    printf("\nCURRENT INVENTORY:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strlen(inventory[i].name) > 0) {
            printf("%s : %d pcs @ %.2f$ each\n", inventory[i].name, inventory[i].stock, inventory[i].price);
        }
    }
}