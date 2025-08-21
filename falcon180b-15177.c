//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CUSTOMERS 100000
#define MAX_TRANSACTIONS 1000000

typedef struct {
    char name[50];
    char address[100];
    int customer_id;
    int balance;
} Customer;

typedef struct {
    char name[50];
    int product_id;
    float price;
    int quantity;
} Product;

typedef struct {
    int transaction_id;
    int customer_id;
    int product_id;
    int quantity;
    float total_price;
} Transaction;

Customer customers[MAX_CUSTOMERS];
Product products[MAX_PRODUCTS];
Transaction transactions[MAX_TRANSACTIONS];

int num_customers = 0;
int num_products = 0;
int num_transactions = 0;

void init() {
    num_customers = 0;
    num_products = 0;
    num_transactions = 0;
}

int add_customer(char* name, char* address, int balance) {
    Customer* customer = &customers[num_customers];
    strcpy(customer->name, name);
    strcpy(customer->address, address);
    customer->customer_id = num_customers;
    customer->balance = balance;
    num_customers++;
    return customer->customer_id;
}

int add_product(char* name, int product_id, float price, int quantity) {
    Product* product = &products[num_products];
    strcpy(product->name, name);
    product->product_id = product_id;
    product->price = price;
    product->quantity = quantity;
    num_products++;
    return product->product_id;
}

int add_transaction(int customer_id, int product_id, int quantity, float total_price) {
    Transaction* transaction = &transactions[num_transactions];
    transaction->transaction_id = num_transactions;
    transaction->customer_id = customer_id;
    transaction->product_id = product_id;
    transaction->quantity = quantity;
    transaction->total_price = total_price;
    num_transactions++;
    return transaction->transaction_id;
}

void print_customer(int customer_id) {
    Customer* customer = &customers[customer_id];
    printf("Name: %s\nAddress: %s\nCustomer ID: %d\nBalance: %d\n", customer->name, customer->address, customer->customer_id, customer->balance);
}

void print_product(int product_id) {
    Product* product = &products[product_id];
    printf("Name: %s\nProduct ID: %d\nPrice: %f\nQuantity: %d\n", product->name, product->product_id, product->price, product->quantity);
}

void print_transaction(int transaction_id) {
    Transaction* transaction = &transactions[transaction_id];
    printf("Transaction ID: %d\nCustomer ID: %d\nProduct ID: %d\nQuantity: %d\nTotal Price: %f\n", transaction->transaction_id, transaction->customer_id, transaction->product_id, transaction->quantity, transaction->total_price);
}

int main() {
    init();

    int customer_id = add_customer("John Doe", "123 Main St", 1000);
    int product_id = add_product("Widget", 1, 10.99, 100);
    int transaction_id = add_transaction(customer_id, product_id, 10, 109.90);

    print_customer(customer_id);
    print_product(product_id);
    print_transaction(transaction_id);

    return 0;
}