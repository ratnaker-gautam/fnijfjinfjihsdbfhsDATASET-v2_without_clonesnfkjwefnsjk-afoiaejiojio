//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 50

typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone;
} Customer;

typedef struct {
    int id;
    char name[50];
    char description[100];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];

int num_products = 0, num_customers = 0;

void add_product(Product *p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(products[num_products].name, p->name);
    strcpy(products[num_products].description, p->description);
    products[num_products].id = num_products + 1;
    products[num_products].price = p->price;
    products[num_products].quantity = p->quantity;
    num_products++;
}

void add_customer(Customer *c) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }
    strcpy(customers[num_customers].name, c->name);
    strcpy(customers[num_customers].address, c->address);
    customers[num_customers].id = num_customers + 1;
    customers[num_customers].phone = c->phone;
    num_customers++;
}

void display_products() {
    printf("Product ID\tProduct Name\tDescription\tPrice\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%.2f\t%d\n", products[i].id, products[i].name, products[i].description, products[i].price, products[i].quantity);
    }
}

void display_customers() {
    printf("Customer ID\tCustomer Name\tAddress\tPhone\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d\t%s\t%s\t%d\n", customers[i].id, customers[i].name, customers[i].address, customers[i].phone);
    }
}

int main() {
    Customer c1 = {1, "John Doe", "123 Main St.", 1234567890};
    add_customer(&c1);

    Product p1 = {1, "Aspirin", "Pain reliever", 5.99, 50};
    add_product(&p1);

    display_customers();
    display_products();

    return 0;
}