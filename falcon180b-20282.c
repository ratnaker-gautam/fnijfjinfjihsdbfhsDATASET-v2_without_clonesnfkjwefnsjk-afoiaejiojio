//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CUSTOMERS 1000

typedef struct {
    char name[100];
    int quantity;
} Product;

typedef struct {
    char name[100];
    int id;
    float balance;
} Customer;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];

int num_products = 0;
int num_customers = 0;

void add_product(Product* p) {
    strcpy(products[num_products].name, p->name);
    products[num_products].quantity = p->quantity;
    num_products++;
}

void add_customer(Customer* c) {
    strcpy(customers[num_customers].name, c->name);
    customers[num_customers].id = c->id;
    customers[num_customers].balance = c->balance;
    num_customers++;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s - %d\n", products[i].name, products[i].quantity);
    }
}

void print_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s - ID: %d - Balance: %.2f\n", customers[i].name, customers[i].id, customers[i].balance);
    }
}

int main() {
    // Add products
    Product p1 = {"Apple", 100};
    Product p2 = {"Banana", 200};
    Product p3 = {"Orange", 300};
    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    // Add customers
    Customer c1 = {"John", 1, 0.0};
    Customer c2 = {"Jane", 2, 0.0};
    Customer c3 = {"Bob", 3, 0.0};
    add_customer(&c1);
    add_customer(&c2);
    add_customer(&c3);

    // Print products and customers
    print_products();
    print_customers();

    return 0;
}