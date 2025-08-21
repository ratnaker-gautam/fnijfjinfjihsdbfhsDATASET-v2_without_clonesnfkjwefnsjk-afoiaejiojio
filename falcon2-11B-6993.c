//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
    int quantity;
    double price;
    bool available;
} Product;

typedef struct {
    char name[20];
    int id;
    double price;
    int quantity;
    bool available;
} Customer;

void createProduct(Product *product) {
    product->id = rand() % 1000;
    strcpy(product->name, "Product ");
    sprintf(product->name + 7, "%d", product->id);
    product->quantity = 10;
    product->price = 100.0;
    product->available = true;
}

void createCustomer(Customer *customer) {
    customer->id = rand() % 1000;
    strcpy(customer->name, "Customer ");
    sprintf(customer->name + 7, "%d", customer->id);
    customer->price = 100.0;
    customer->quantity = 10;
    customer->available = true;
}

void addProduct(Product *products, int count) {
    for (int i = 0; i < count; i++) {
        createProduct(&products[i]);
    }
}

void addCustomer(Customer *customers, int count) {
    for (int i = 0; i < count; i++) {
        createCustomer(&customers[i]);
    }
}

void printProducts(Product *products, int count) {
    for (int i = 0; i < count; i++) {
        printf("Product %d: %s, %d, $%.2f, %s\n", products[i].id, products[i].name, products[i].quantity, products[i].price, (products[i].available? "available" : "not available"));
    }
}

void printCustomers(Customer *customers, int count) {
    for (int i = 0; i < count; i++) {
        printf("Customer %d: %s, $%.2f, %d\n", customers[i].id, customers[i].name, customers[i].price, customers[i].quantity);
    }
}

int main() {
    Product products[10];
    Customer customers[10];

    srand(time(NULL));
    addProduct(products, 10);
    addCustomer(customers, 10);

    printProducts(products, 10);
    printCustomers(customers, 10);

    return 0;
}