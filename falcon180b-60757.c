//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure of the inventory
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// Function to initialize the inventory
void init_inventory(Inventory* inv) {
    memset(inv->products, 0, sizeof(Product) * MAX_PRODUCTS);
    inv->num_products = 0;
}

// Function to add a product to the inventory
void add_product(Inventory* inv, char* name, int quantity, float price) {
    if (inv->num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strncpy(inv->products[inv->num_products].name, name, 49);
    inv->products[inv->num_products].quantity = quantity;
    inv->products[inv->num_products].price = price;

    inv->num_products++;
}

// Function to remove a product from the inventory
void remove_product(Inventory* inv, int index) {
    if (index >= inv->num_products || index < 0) {
        printf("Invalid product index.\n");
        return;
    }

    inv->num_products--;
    for (int i = index; i < inv->num_products; i++) {
        strncpy(inv->products[i].name, inv->products[i+1].name, 49);
        inv->products[i].quantity = inv->products[i+1].quantity;
        inv->products[i].price = inv->products[i+1].price;
    }
}

// Function to print the inventory
void print_inventory(Inventory* inv) {
    printf("Product Inventory:\n");
    for (int i = 0; i < inv->num_products; i++) {
        printf("%d. %s - %d units - $%.2f\n", i+1, inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// Function to search for a product in the inventory
int search_product(Inventory* inv, char* name) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Inventory inv;
    init_inventory(&inv);

    add_product(&inv, "Apples", 10, 1.99);
    add_product(&inv, "Oranges", 5, 0.99);
    add_product(&inv, "Bananas", 20, 1.49);

    print_inventory(&inv);

    int index = search_product(&inv, "Bananas");
    if (index!= -1) {
        remove_product(&inv, index);
    }

    print_inventory(&inv);

    return 0;
}