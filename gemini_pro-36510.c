//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory structure
typedef struct inventory {
    product products[100];
    int num_products;
} inventory;

// Function to add a product to the inventory
void add_product(inventory *inv, product p) {
    // Check if the inventory is full
    if (inv->num_products == 100) {
        printf("Inventory is full!\n");
        return;
    }

    // Add the product to the inventory
    inv->products[inv->num_products] = p;
    inv->num_products++;
}

// Function to remove a product from the inventory
void remove_product(inventory *inv, char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            break;
        }
    }

    // If the product was not found, print an error message
    if (i == inv->num_products) {
        printf("Product not found!\n");
        return;
    }

    // Remove the product from the inventory
    for (i = i + 1; i < inv->num_products; i++) {
        inv->products[i - 1] = inv->products[i];
    }
    inv->num_products--;
}

// Function to search for a product in the inventory
product *search_product(inventory *inv, char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            return &inv->products[i];
        }
    }

    // If the product was not found, return NULL
    return NULL;
}

// Function to print the inventory
void print_inventory(inventory *inv) {
    // Print the header
    printf("Inventory:\n");
    printf("Name\tQuantity\tPrice\n");

    // Print the products
    int i;
    for (i = 0; i < inv->num_products; i++) {
        printf("%s\t%d\t%.2f\n", inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// Main function
int main() {
    // Create an inventory
    inventory inv;
    inv.num_products = 0;

    // Add some products to the inventory
    product p1 = {"Apple", 10, 1.00};
    add_product(&inv, p1);
    product p2 = {"Orange", 5, 1.50};
    add_product(&inv, p2);
    product p3 = {"Banana", 15, 0.75};
    add_product(&inv, p3);

    // Print the inventory
    print_inventory(&inv);

    // Search for a product in the inventory
    product *p = search_product(&inv, "Banana");
    if (p != NULL) {
        printf("Found product: %s\n", p->name);
    } else {
        printf("Product not found!\n");
    }

    // Remove a product from the inventory
    remove_product(&inv, "Orange");

    // Print the inventory
    print_inventory(&inv);

    return 0;
}