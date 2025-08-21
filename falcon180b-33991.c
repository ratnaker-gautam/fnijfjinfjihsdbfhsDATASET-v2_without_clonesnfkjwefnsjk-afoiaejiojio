//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a product
typedef struct {
    char name[100];
    int quantity;
    float price;
} Product;

// Define the structure of an inventory
typedef struct {
    Product products[100];
    int num_products;
} Inventory;

// Function to initialize an inventory
void init_inventory(Inventory *inv) {
    inv->num_products = 0;
}

// Function to add a product to an inventory
void add_product(Inventory *inv, Product product) {
    if (inv->num_products >= 100) {
        printf("Error: Inventory is full.\n");
        return;
    }
    inv->products[inv->num_products++] = product;
}

// Function to search for a product in an inventory
int search_product(Inventory inv, char *name) {
    for (int i = 0; i < inv.num_products; i++) {
        if (strcmp(inv.products[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a product in an inventory
void update_quantity(Inventory *inv, char *name, int quantity) {
    int index = search_product(*inv, name);
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }
    inv->products[index].quantity += quantity;
}

// Function to display the inventory
void display_inventory(Inventory inv) {
    printf("Inventory:\n");
    for (int i = 0; i < inv.num_products; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: $%.2f\n", inv.products[i].name, inv.products[i].quantity, inv.products[i].price);
    }
}

// Main function
int main() {
    // Initialize the inventory
    Inventory inv;
    init_inventory(&inv);

    // Add some products
    add_product(&inv, (Product) {"Romeo's Love Potion", 10, 5.99});
    add_product(&inv, (Product) {"Juliet's Secret Perfume", 5, 9.99});

    // Display the inventory
    display_inventory(inv);

    // Update the quantity of a product
    update_quantity(&inv, "Romeo's Love Potion", 5);

    // Display the updated inventory
    display_inventory(inv);

    return 0;
}