//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 50
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[100];
    int quantity;
    double price;
} Product;

typedef struct {
    char name[100];
    int customer_id;
    double balance;
} Customer;

typedef struct {
    int product_id;
    int customer_id;
    int quantity;
    double total_price;
} Transaction;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

int num_products = 0;
int num_customers = 0;
int num_transactions = 0;

void add_product(char* name, int quantity, double price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: too many products\n");
        return;
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    num_products++;
}

void add_customer(char* name, double balance) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: too many customers\n");
        return;
    }
    strcpy(customers[num_customers].name, name);
    customers[num_customers].balance = balance;
    num_customers++;
}

void add_transaction(int product_id, int customer_id, int quantity, double total_price) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: too many transactions\n");
        return;
    }
    transactions[num_transactions].product_id = product_id;
    transactions[num_transactions].customer_id = customer_id;
    transactions[num_transactions].quantity = quantity;
    transactions[num_transactions].total_price = total_price;
    num_transactions++;
}

void print_products() {
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void print_customers() {
    int i;
    for (i = 0; i < num_customers; i++) {
        printf("%s - balance: $%.2f\n", customers[i].name, customers[i].balance);
    }
}

void print_transactions() {
    int i;
    for (i = 0; i < num_transactions; i++) {
        printf("Transaction #%d:\n", i + 1);
        printf("Product: %s\n", products[transactions[i].product_id].name);
        printf("Customer: %s\n", customers[transactions[i].customer_id].name);
        printf("Quantity: %d\n", transactions[i].quantity);
        printf("Total price: $%.2f\n\n", transactions[i].total_price);
    }
}

int main() {
    add_product("Food", 100, 1.00);
    add_product("Water", 50, 0.50);
    add_product("Medicine", 20, 5.00);
    add_customer("John", 100.00);
    add_customer("Jane", 50.00);
    add_customer("Bob", 25.00);
    add_transaction(0, 0, 10, 10.00);
    add_transaction(1, 1, 5, 2.50);
    add_transaction(2, 2, 1, 5.00);
    print_products();
    print_customers();
    print_transactions();
    return 0;
}