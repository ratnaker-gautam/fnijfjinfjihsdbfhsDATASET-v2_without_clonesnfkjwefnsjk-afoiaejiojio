//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_CAPACITY 1000
#define MAX_PRODUCT_NAME_LENGTH 100
#define MAX_WAREHOUSE_NAME_LENGTH 100

typedef struct {
    char product_name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    char warehouse_name[MAX_WAREHOUSE_NAME_LENGTH];
    int capacity;
    int current_quantity;
    Product products[MAX_WAREHOUSE_CAPACITY];
} Warehouse;

void initialize_warehouse(Warehouse* warehouse, char* name, int capacity) {
    strcpy(warehouse->warehouse_name, name);
    warehouse->capacity = capacity;
    warehouse->current_quantity = 0;
}

void add_product(Warehouse* warehouse, Product product) {
    int index = 0;
    for (index = 0; index < warehouse->current_quantity; index++) {
        if (strcmp(warehouse->products[index].product_name, product.product_name) == 0) {
            warehouse->products[index].quantity += product.quantity;
            return;
        }
    }
    if (warehouse->current_quantity >= warehouse->capacity) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[index].product_name, product.product_name);
    warehouse->products[index].quantity = product.quantity;
    warehouse->products[index].price = product.price;
    warehouse->current_quantity++;
}

void remove_product(Warehouse* warehouse, char* product_name) {
    int index = 0;
    for (index = 0; index < warehouse->current_quantity; index++) {
        if (strcmp(warehouse->products[index].product_name, product_name) == 0) {
            warehouse->products[index] = warehouse->products[warehouse->current_quantity - 1];
            warehouse->current_quantity--;
            return;
        }
    }
    printf("Product not found.\n");
}

void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse Name: %s\n", warehouse->warehouse_name);
    printf("Capacity: %d\n", warehouse->capacity);
    printf("Current Quantity: %d\n", warehouse->current_quantity);
    printf("Products:\n");
    int index = 0;
    for (index = 0; index < warehouse->current_quantity; index++) {
        printf("Product Name: %s\n", warehouse->products[index].product_name);
        printf("Quantity: %d\n", warehouse->products[index].quantity);
        printf("Price: $%.2f\n", warehouse->products[index].price);
        printf("\n");
    }
}

int main() {
    Warehouse warehouse1;
    initialize_warehouse(&warehouse1, "Warehouse 1", 1000);
    add_product(&warehouse1, (Product) {"Product 1", 10, 5.00});
    add_product(&warehouse1, (Product) {"Product 2", 20, 10.00});
    display_warehouse(&warehouse1);
    remove_product(&warehouse1, "Product 1");
    display_warehouse(&warehouse1);
    return 0;
}