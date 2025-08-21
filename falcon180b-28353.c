//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

// Define surrealist constants
#define WAREHOUSE_CAPACITY 42
#define MAX_PRODUCTS 13

// Define surrealist data types
typedef struct {
    char name[100];
    int quantity;
    double price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

// Initialize surrealist warehouse
void init_warehouse(Warehouse *wh) {
    wh->num_products = 0;
}

// Add surrealist product to warehouse
void add_product(Warehouse *wh, Product product) {
    if (wh->num_products >= WAREHOUSE_CAPACITY) {
        printf("The warehouse is full!\n");
        return;
    }
    wh->products[wh->num_products++] = product;
}

// Remove surrealist product from warehouse
void remove_product(Warehouse *wh, int index) {
    if (index >= wh->num_products) {
        printf("Invalid product index!\n");
        return;
    }
    wh->num_products--;
}

// Display surrealist warehouse inventory
void display_inventory(Warehouse *wh) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < wh->num_products; i++) {
        printf("%s - Quantity: %d - Price: $%.2f\n", wh->products[i].name, wh->products[i].quantity, wh->products[i].price);
    }
}

// Main function of surrealist warehouse management system
int main() {
    // Initialize surrealist warehouse
    Warehouse wh;
    init_warehouse(&wh);

    // Add surrealist products to warehouse
    add_product(&wh, (Product) {"Surrealist Painting", 1, 1000.00});
    add_product(&wh, (Product) {"Melted Clock", 3, 500.00});
    add_product(&wh, (Product) {"Levitating Elephant", 2, 2000.00});

    // Display surrealist warehouse inventory
    display_inventory(&wh);

    // Remove surrealist product from warehouse
    remove_product(&wh, 2);

    // Display surrealist warehouse inventory again
    display_inventory(&wh);

    return 0;
}