//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[50];
    char address[100];
    int quantity;
    int price;
} Product;

typedef struct {
    Product product[MAX_SIZE];
    int size;
} Warehouse;

Warehouse create_warehouse() {
    Warehouse warehouse;
    warehouse.size = 0;
    return warehouse;
}

void add_product(Warehouse* warehouse, Product product) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->product[warehouse->size].name, product.name);
    strcpy(warehouse->product[warehouse->size].address, product.address);
    warehouse->product[warehouse->size].id = product.id;
    warehouse->product[warehouse->size].quantity = product.quantity;
    warehouse->product[warehouse->size].price = product.price;
    warehouse->size++;
}

void remove_product(Warehouse* warehouse, int id) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->product[i].id == id) {
            memset(&warehouse->product[i], 0, sizeof(Product));
            warehouse->size--;
            return;
        }
    }
}

void display_products(Warehouse warehouse) {
    int i;
    for (i = 0; i < warehouse.size; i++) {
        printf("ID: %d, Name: %s, Address: %s, Quantity: %d, Price: %d\n",
               warehouse.product[i].id,
               warehouse.product[i].name,
               warehouse.product[i].address,
               warehouse.product[i].quantity,
               warehouse.product[i].price);
    }
}

int main() {
    Warehouse warehouse = create_warehouse();
    Product product1 = {1, "Product 1", "Address 1", 10, 100};
    Product product2 = {2, "Product 2", "Address 2", 20, 200};
    Product product3 = {3, "Product 3", "Address 3", 30, 300};
    add_product(&warehouse, product1);
    add_product(&warehouse, product2);
    add_product(&warehouse, product3);
    display_products(warehouse);
    remove_product(&warehouse, 2);
    display_products(warehouse);
    return 0;
}