//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_CAPACITY 1000

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure of a warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_CAPACITY];
    int num_products;
} Warehouse;

// Function to initialize an empty warehouse
void init_warehouse(Warehouse* w) {
    w->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse* w, Product p) {
    if (w->num_products >= MAX_WAREHOUSE_CAPACITY) {
        printf("Warehouse is full.\n");
        return;
    }
    w->products[w->num_products++] = p;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            printf("Product removed successfully.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

// Function to display all products in the warehouse
void display_products(Warehouse* w) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: $%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    // Initialize an empty warehouse
    Warehouse w;
    init_warehouse(&w);

    // Add some products to the warehouse
    Product p1 = {"Apple", 100, 0.50};
    Product p2 = {"Banana", 50, 0.25};
    Product p3 = {"Orange", 25, 0.75};
    add_product(&w, p1);
    add_product(&w, p2);
    add_product(&w, p3);

    // Display all products in the warehouse
    display_products(&w);

    // Remove a product from the warehouse
    remove_product(&w, "Banana");

    // Display all products in the warehouse again
    display_products(&w);

    return 0;
}