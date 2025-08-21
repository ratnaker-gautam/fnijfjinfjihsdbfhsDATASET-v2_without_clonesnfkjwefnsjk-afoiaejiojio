//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000 // maximum number of products
#define MAX_NAME_LEN 50 // maximum length of product name

// product structure
typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} Product;

// inventory structure
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// initialize inventory
void init_inventory(Inventory *inv) {
    inv->num_products = 0;
}

// add product to inventory
void add_product(Inventory *inv, Product product) {
    if (inv->num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    inv->products[inv->num_products] = product;
    inv->num_products++;
}

// remove product from inventory
void remove_product(Inventory *inv, char *name) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->num_products--;
            memmove(&inv->products[i], &inv->products[i+1], sizeof(Product) * (inv->num_products - i));
            break;
        }
    }
}

// update product quantity in inventory
void update_quantity(Inventory *inv, char *name, int quantity) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].quantity = quantity;
            break;
        }
    }
}

// print inventory
void print_inventory(Inventory *inv) {
    printf("Inventory:\n");
    printf("--------------------\n");
    printf("Product Name | Quantity | Price\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < inv->num_products; i++) {
        printf("%-30s | %d | $%.2f\n", inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// main function
int main() {
    Inventory inv;
    init_inventory(&inv);
    add_product(&inv, (Product) {"Apple", 10, 0.50});
    add_product(&inv, (Product) {"Banana", 5, 0.25});
    add_product(&inv, (Product) {"Orange", 20, 0.75});
    print_inventory(&inv);
    update_quantity(&inv, "Banana", 10);
    print_inventory(&inv);
    remove_product(&inv, "Banana");
    print_inventory(&inv);
    return 0;
}