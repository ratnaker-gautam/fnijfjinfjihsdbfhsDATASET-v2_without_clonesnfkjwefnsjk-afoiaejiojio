//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_STOCK 1000

// Define the structure for the product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure for the warehouse
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
    int total_stock;
} Warehouse;

// Function to initialize the warehouse
void init_warehouse(Warehouse* w) {
    memset(w->products, 0, sizeof(w->products));
    w->num_products = 0;
    w->total_stock = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse* w, char* name, int quantity, float price) {
    if (w->num_products == MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(w->products[w->num_products].name, name);
    w->products[w->num_products].quantity = quantity;
    w->products[w->num_products].price = price;
    w->num_products++;
    w->total_stock += quantity;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* w, int index) {
    if (index < 0 || index >= w->num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    w->total_stock -= w->products[index].quantity;
    for (int i = index; i < w->num_products - 1; i++) {
        memcpy(&w->products[i], &w->products[i + 1], sizeof(Product));
    }
    w->num_products--;
}

// Function to display the warehouse inventory
void display_inventory(Warehouse* w) {
    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < w->num_products; i++) {
        printf("%s\t%d\t%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
    printf("\nTotal Stock: %d\n", w->total_stock);
}

// Function to search for a product in the warehouse
int search_product(Warehouse* w, char* name) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Warehouse w;
    init_warehouse(&w);
    add_product(&w, "Product A", 100, 5.00);
    add_product(&w, "Product B", 200, 10.00);
    add_product(&w, "Product C", 300, 15.00);
    display_inventory(&w);
    remove_product(&w, 1);
    display_inventory(&w);
    int index = search_product(&w, "Product B");
    if (index!= -1) {
        printf("Index of Product B: %d\n", index);
    }
    return 0;
}