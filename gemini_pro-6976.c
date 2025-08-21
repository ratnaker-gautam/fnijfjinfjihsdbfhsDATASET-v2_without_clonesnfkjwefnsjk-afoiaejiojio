//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    int id;
    char name[50];
    int quantity;
    float price;
} product;

// Define the structure of the inventory
typedef struct inventory {
    product products[MAX_PRODUCTS];
    int num_products;
} inventory;

// Initialize the inventory
inventory inv = {
    .num_products = 0
};

// Function to add a product to the inventory
void add_product(product p) {
    if (inv.num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full!\n");
        return;
    }
    inv.products[inv.num_products++] = p;
}

// Function to remove a product from the inventory
void remove_product(int id) {
    for (int i = 0; i < inv.num_products; i++) {
        if (inv.products[i].id == id) {
            for (int j = i; j < inv.num_products - 1; j++) {
                inv.products[j] = inv.products[j + 1];
            }
            inv.num_products--;
            return;
        }
    }
    printf("Error: Product not found!\n");
}

// Function to update a product in the inventory
void update_product(product p) {
    for (int i = 0; i < inv.num_products; i++) {
        if (inv.products[i].id == p.id) {
            inv.products[i] = p;
            return;
        }
    }
    printf("Error: Product not found!\n");
}

// Function to search for a product in the inventory
product *search_product(int id) {
    for (int i = 0; i < inv.num_products; i++) {
        if (inv.products[i].id == id) {
            return &inv.products[i];
        }
    }
    return NULL;
}

// Function to print the inventory
void print_inventory() {
    printf("Inventory:\n");
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf("| ID | Name | Quantity | Price |\n");
    printf("-----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < inv.num_products; i++) {
        printf("| %2d | %-50s | %7d | %6.2f |\n", inv.products[i].id, inv.products[i].name, inv.products[i].quantity, inv.products[i].price);
    }
    printf("-----------------------------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Add some products to the inventory
    product p1 = { .id = 1, .name = "Apple", .quantity = 10, .price = 1.0 };
    product p2 = { .id = 2, .name = "Banana", .quantity = 20, .price = 1.5 };
    product p3 = { .id = 3, .name = "Orange", .quantity = 30, .price = 2.0 };
    product p4 = { .id = 4, .name = "Grape", .quantity = 40, .price = 2.5 };
    product p5 = { .id = 5, .name = "Strawberry", .quantity = 50, .price = 3.0 };
    add_product(p1);
    add_product(p2);
    add_product(p3);
    add_product(p4);
    add_product(p5);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(3);

    // Update a product in the inventory
    p4.quantity = 100;
    update_product(p4);

    // Search for a product in the inventory
    product *p = search_product(2);
    if (p != NULL) {
        printf("Product found:\n");
        printf("--------------------------------------------\n");
        printf("ID: %d\n", p->id);
        printf("Name: %s\n", p->name);
        printf("Quantity: %d\n", p->quantity);
        printf("Price: %.2f\n", p->price);
        printf("--------------------------------------------\n");
    } else {
        printf("Product not found!\n");
    }

    // Print the inventory after the changes
    print_inventory();

    return 0;
}