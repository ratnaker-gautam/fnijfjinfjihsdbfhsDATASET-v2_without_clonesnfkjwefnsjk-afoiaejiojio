//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

typedef struct {
    int id;
    char name[50];
    char address[100];
} Customer;

typedef struct {
    int id;
    Customer customer;
    Product product;
    int quantity;
} Order;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];
Order orders[MAX_ORDERS];

int num_products = 0;
int num_customers = 0;
int num_orders = 0;

void add_product(Product p) {
    products[num_products++] = p;
}

void add_customer(Customer c) {
    customers[num_customers++] = c;
}

void add_order(Order o) {
    orders[num_orders++] = o;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - %.2f - %d\n", i+1, products[i].name, products[i].price, products[i].quantity);
    }
}

void print_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d. %s - %s\n", i+1, customers[i].name, customers[i].address);
    }
}

void print_orders() {
    printf("Orders:\n");
    for (int i = 0; i < num_orders; i++) {
        printf("%d. Customer: %s\n", i+1, orders[i].customer.name);
        printf("          Product: %s - %.2f - %d\n", orders[i].product.name, orders[i].product.price, orders[i].product.quantity);
        printf("          Quantity: %d\n", orders[i].quantity);
        printf("\n");
    }
}

int main() {
    // Add products
    add_product((Product){1, "Apple", 0.50, 100});
    add_product((Product){2, "Banana", 0.25, 200});
    add_product((Product){3, "Cherry", 0.75, 50});

    // Add customers
    add_customer((Customer){1, "John Doe", "123 Main St."});
    add_customer((Customer){2, "Jane Smith", "456 Elm St."});

    // Add orders
    add_order((Order){1, (Customer){1, "John Doe", "123 Main St."}, (Product){1, "Apple", 0.50, 100}, 10});
    add_order((Order){2, (Customer){2, "Jane Smith", "456 Elm St."}, (Product){2, "Banana", 0.25, 200}, 20});

    // Print products
    print_products();

    // Print customers
    print_customers();

    // Print orders
    print_orders();

    return 0;
}