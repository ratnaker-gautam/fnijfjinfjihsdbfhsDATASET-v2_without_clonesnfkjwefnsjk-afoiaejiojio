//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 50
#define MAX_TRANSACTIONS 100

struct Product {
    char name[50];
    int quantity;
    float price;
};

struct Customer {
    char name[50];
    int customer_id;
    float credit_limit;
};

struct Transaction {
    int transaction_id;
    int customer_id;
    int product_id;
    int quantity;
    float total_price;
};

int main() {
    FILE *product_file, *customer_file, *transaction_file;
    product_file = fopen("products.txt", "w");
    customer_file = fopen("customers.txt", "w");
    transaction_file = fopen("transactions.txt", "w");

    int i, j, k;
    for (i = 1; i <= MAX_PRODUCTS; i++) {
        struct Product product;
        sprintf(product.name, "Product %d", i);
        product.quantity = rand() % 100 + 1;
        product.price = rand() % 1000 / 100 + 1;
        fprintf(product_file, "%s %d %.2f\n", product.name, product.quantity, product.price);
    }

    for (i = 1; i <= MAX_CUSTOMERS; i++) {
        struct Customer customer;
        sprintf(customer.name, "Customer %d", i);
        customer.customer_id = i;
        customer.credit_limit = rand() % 10000 + 1;
        fprintf(customer_file, "%s %d %.2f\n", customer.name, customer.customer_id, customer.credit_limit);
    }

    for (i = 1; i <= MAX_TRANSACTIONS; i++) {
        struct Transaction transaction;
        transaction.transaction_id = i;
        transaction.customer_id = rand() % MAX_CUSTOMERS + 1;
        transaction.product_id = rand() % MAX_PRODUCTS + 1;
        transaction.quantity = rand() % 10 + 1;
        transaction.total_price = transaction.quantity * (rand() % 100 + 1);
        fprintf(transaction_file, "%d %d %d %d %.2f\n", transaction.transaction_id, transaction.customer_id, transaction.product_id, transaction.quantity, transaction.total_price);
    }

    fclose(product_file);
    fclose(customer_file);
    fclose(transaction_file);

    return 0;
}