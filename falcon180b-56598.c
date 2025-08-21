//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000 // maximum number of products in the inventory

// struct to represent a product
typedef struct {
    char name[50];
    char description[100];
    float price;
    int quantity;
} Product;

// struct to represent the inventory
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// function to initialize the inventory
void init_inventory(Inventory *inv) {
    inv->num_products = 0;
}

// function to add a product to the inventory
void add_product(Inventory *inv, Product product) {
    if (inv->num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    inv->products[inv->num_products] = product;
    inv->num_products++;
}

// function to search for a product by name
int search_product_by_name(Inventory *inv, char *name) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // product not found
}

// function to print the inventory
void print_inventory(Inventory *inv) {
    printf("Inventory:\n");
    for (int i = 0; i < inv->num_products; i++) {
        printf("%d. %s - %s - $%.2f - %d\n", i+1, inv->products[i].name, inv->products[i].description, inv->products[i].price, inv->products[i].quantity);
    }
}

// function to update the quantity of a product
void update_quantity(Inventory *inv, char *name, int quantity) {
    int index = search_product_by_name(inv, name);
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }
    inv->products[index].quantity = quantity;
}

// function to delete a product from the inventory
void delete_product(Inventory *inv, char *name) {
    int index = search_product_by_name(inv, name);
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }
    for (int i = index; i < inv->num_products-1; i++) {
        inv->products[i] = inv->products[i+1];
    }
    inv->num_products--;
}

// main function
int main() {
    // initialize the inventory
    Inventory inv;
    init_inventory(&inv);

    // add some products
    Product p1 = {"Apple", "Fresh and juicy", 0.50, 100};
    Product p2 = {"Banana", "Yellow and sweet", 0.25, 200};
    Product p3 = {"Orange", "Citrusy and refreshing", 0.75, 50};
    add_product(&inv, p1);
    add_product(&inv, p2);
    add_product(&inv, p3);

    // print the inventory
    print_inventory(&inv);

    // update the quantity of a product
    update_quantity(&inv, "Banana", 150);

    // print the inventory again
    print_inventory(&inv);

    // delete a product
    delete_product(&inv, "Orange");

    // print the inventory again
    print_inventory(&inv);

    return 0;
}