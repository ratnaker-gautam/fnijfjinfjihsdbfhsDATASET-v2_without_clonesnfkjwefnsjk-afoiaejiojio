//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a customer
struct Customer {
    char name[20];
    char address[50];
    int age;
    char gender;
    float balance;
};

// Struct to represent a product
struct Product {
    char name[20];
    float price;
    int quantity;
};

// Struct to represent an order
struct Order {
    int id;
    struct Customer customer;
    struct Product product;
    int quantity;
    float total_price;
};

// Function to add a new customer
void add_customer(struct Customer *customers, int *num_customers, char *name, char *address, int age, char gender) {
    // Check if there is enough space for the new customer
    if (*num_customers >= 100) {
        printf("Cannot add more customers, the limit is 100.\n");
        return;
    }

    // Add the new customer to the array
    strcpy(customers[*num_customers].name, name);
    strcpy(customers[*num_customers].address, address);
    customers[*num_customers].age = age;
    customers[*num_customers].gender = gender;
    customers[*num_customers].balance = 0;

    // Increment the number of customers
    (*num_customers)++;
}

// Function to add a new product
void add_product(struct Product *products, int *num_products, char *name, float price, int quantity) {
    // Check if there is enough space for the new product
    if (*num_products >= 100) {
        printf("Cannot add more products, the limit is 100.\n");
        return;
    }

    // Add the new product to the array
    strcpy(products[*num_products].name, name);
    products[*num_products].price = price;
    products[*num_products].quantity = quantity;

    // Increment the number of products
    (*num_products)++;
}

// Function to add a new order
void add_order(struct Order *orders, int *num_orders, struct Customer customer, struct Product product, int quantity) {
    // Check if there is enough space for the new order
    if (*num_orders >= 100) {
        printf("Cannot add more orders, the limit is 100.\n");
        return;
    }

    // Add the new order to the array
    orders[*num_orders].id = *num_orders;
    orders[*num_orders].customer = customer;
    orders[*num_orders].product = product;
    orders[*num_orders].quantity = quantity;
    orders[*num_orders].total_price = product.price * quantity;

    // Increment the number of orders
    (*num_orders)++;
}

// Function to display all customers
void display_customers(struct Customer *customers, int num_customers) {
    // Print the number of customers
    printf("Number of customers: %d\n", num_customers);

    // Print the customer details
    for (int i = 0; i < num_customers; i++) {
        printf("Customer %d: %s (%s)\n", i, customers[i].name, customers[i].address);
    }
}

// Function to display all products
void display_products(struct Product *products, int num_products) {
    // Print the number of products
    printf("Number of products: %d\n", num_products);

    // Print the product details
    for (int i = 0; i < num_products; i++) {
        printf("Product %d: %s (%0.2f)\n", i, products[i].name, products[i].price);
    }
}

// Function to display all orders
void display_orders(struct Order *orders, int num_orders) {
    // Print the number of orders
    printf("Number of orders: %d\n", num_orders);

    // Print the order details
    for (int i = 0; i < num_orders; i++) {
        printf("Order %d: %s (%s) %d x %0.2f = %0.2f\n", orders[i].id, orders[i].customer.name, orders[i].product.name, orders[i].quantity, orders[i].product.price, orders[i].total_price);
    }
}

int main() {
    // Declare variables
    struct Customer customers[100];
    int num_customers = 0;
    struct Product products[100];
    int num_products = 0;
    struct Order orders[100];
    int num_orders = 0;

    // Add customers
    add_customer(&customers, &num_customers, "John Doe", "123 Main St", 30, 'M');
    add_customer(&customers, &num_customers, "Jane Doe", "456 Elm St", 25, 'F');
    add_customer(&customers, &num_customers, "Bob Smith", "789 Oak St", 40, 'M');

    // Add products
    add_product(&products, &num_products, "Pen", 1.50, 100);
    add_product(&products, &num_products, "Paper", 2.50, 50);
    add_product(&products, &num_products, "Marker", 3.50, 25);

    // Add orders
    add_order(&orders, &num_orders, customers[0], products[0], 10);
    add_order(&orders, &num_orders, customers[1], products[1], 20);
    add_order(&orders, &num_orders, customers[2], products[2], 5);

    // Display customers
    display_customers(customers, num_customers);

    // Display products
    display_products(products, num_products);

    // Display orders
    display_orders(orders, num_orders);

    return 0;
}