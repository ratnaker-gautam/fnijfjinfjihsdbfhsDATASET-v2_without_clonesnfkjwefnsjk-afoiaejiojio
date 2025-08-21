//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Product struct
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Warehouse struct
typedef struct {
    int num_products;
    Product products[MAX_PRODUCTS];
} Warehouse;

// Function to add a product to the warehouse
void add_product(Warehouse* w, char* name, int quantity, float price) {
    if (w->num_products >= MAX_PRODUCTS) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(w->products[w->num_products].name, name);
    w->products[w->num_products].quantity = quantity;
    w->products[w->num_products].price = price;
    w->num_products++;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            memmove(&w->products[i], &w->products[i+1], sizeof(Product) * (w->num_products - i - 1));
            break;
        }
    }
}

// Function to print the contents of the warehouse
void print_warehouse(Warehouse* w) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        printf("%s - %d items - $%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

// Main function
int main() {
    Warehouse w;
    w.num_products = 0;

    // Add some products
    add_product(&w, "Apples", 100, 0.50);
    add_product(&w, "Oranges", 50, 0.75);
    add_product(&w, "Bananas", 25, 0.25);

    // Print the contents of the warehouse
    print_warehouse(&w);

    // Remove a product
    remove_product(&w, "Apples");

    // Print the contents of the warehouse again
    print_warehouse(&w);

    return 0;
}