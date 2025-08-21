//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Product inventory system
typedef struct inventory {
    product products[100];
    int num_products;
} inventory;

// Create a new product
product create_product(char *name, int quantity, float price) {
    product p;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.price = price;
    return p;
}

// Add a product to the inventory
void add_product(inventory *inv, product p) {
    inv->products[inv->num_products] = p;
    inv->num_products++;
}

// Remove a product from the inventory
void remove_product(inventory *inv, char *name) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i] = inv->products[inv->num_products - 1];
            inv->num_products--;
            break;
        }
    }
}

// Get the total value of the inventory
float get_total_value(inventory *inv) {
    float total = 0;
    int i;
    for (i = 0; i < inv->num_products; i++) {
        total += inv->products[i].quantity * inv->products[i].price;
    }
    return total;
}

// Print the inventory
void print_inventory(inventory *inv) {
    int i;
    printf("Product Name\tQuantity\tPrice\n");
    for (i = 0; i < inv->num_products; i++) {
        printf("%s\t\t%d\t%.2f\n", inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// Main function
int main() {
    // Create a new inventory
    inventory inv;
    inv.num_products = 0;

    // Add some products to the inventory
    add_product(&inv, create_product("Apple", 10, 1.0));
    add_product(&inv, create_product("Orange", 20, 1.5));
    add_product(&inv, create_product("Banana", 30, 2.0));

    // Print the inventory
    print_inventory(&inv);

    // Get the total value of the inventory
    float total = get_total_value(&inv);
    printf("Total value of the inventory: %.2f\n", total);

    // Remove a product from the inventory
    remove_product(&inv, "Banana");

    // Print the inventory again
    print_inventory(&inv);

    return 0;
}