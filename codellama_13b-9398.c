//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: synchronous
/*
 * Product Inventory System
 *
 * This program is an example of a simple product inventory system in C.
 * It uses a synchronous approach to manage the inventory of a product.
 */

#include <stdio.h>

// Define the structure for a product
struct product {
    char name[50];
    int quantity;
    double price;
};

// Define the inventory
struct inventory {
    struct product products[10];
    int num_products;
};

// Define the functions
void add_product(struct inventory *inv, struct product product) {
    inv->products[inv->num_products] = product;
    inv->num_products++;
}

void remove_product(struct inventory *inv, char *name) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i] = inv->products[inv->num_products - 1];
            inv->num_products--;
            break;
        }
    }
}

void update_product(struct inventory *inv, char *name, int quantity, double price) {
    for (int i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].quantity = quantity;
            inv->products[i].price = price;
            break;
        }
    }
}

void display_inventory(struct inventory inv) {
    for (int i = 0; i < inv.num_products; i++) {
        printf("%s: %d units, $%.2f each\n", inv.products[i].name, inv.products[i].quantity, inv.products[i].price);
    }
}

int main() {
    // Create an inventory
    struct inventory inv = {
        .num_products = 0,
    };

    // Add some products to the inventory
    add_product(&inv, (struct product){"Apples", 10, 1.5});
    add_product(&inv, (struct product){"Bananas", 5, 2.0});
    add_product(&inv, (struct product){"Oranges", 3, 3.0});

    // Remove a product from the inventory
    remove_product(&inv, "Oranges");

    // Update the quantity and price of a product
    update_product(&inv, "Apples", 8, 1.8);

    // Display the inventory
    display_inventory(inv);

    return 0;
}