//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_CAPACITY 100

// Structure to represent a product
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Structure to represent a warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_CAPACITY];
    int capacity;
    int num_products;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse* w) {
    w->capacity = MAX_WAREHOUSE_CAPACITY;
    w->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse* w, Product p) {
    if (w->num_products >= w->capacity) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }
    w->products[w->num_products++] = p;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (w->products[i].id == id) {
            w->num_products--;
            break;
        }
    }
}

// Function to display the contents of the warehouse
void display_warehouse(Warehouse* w) {
    int i;
    printf("Warehouse contents:\n");
    for (i = 0; i < w->num_products; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n",
               w->products[i].id, w->products[i].name,
               w->products[i].quantity, w->products[i].price);
    }
}

// Function to calculate the total value of products in the warehouse
float calculate_total_value(Warehouse* w) {
    float total_value = 0.0;
    int i;
    for (i = 0; i < w->num_products; i++) {
        total_value += w->products[i].price * w->products[i].quantity;
    }
    return total_value;
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    Product p1 = {1, "Product 1", 10, 5.0};
    add_product(&w, p1);

    Product p2 = {2, "Product 2", 20, 10.0};
    add_product(&w, p2);

    display_warehouse(&w);

    remove_product(&w, 1);

    display_warehouse(&w);

    printf("Total value of products in the warehouse: $%.2f\n",
           calculate_total_value(&w));

    return 0;
}