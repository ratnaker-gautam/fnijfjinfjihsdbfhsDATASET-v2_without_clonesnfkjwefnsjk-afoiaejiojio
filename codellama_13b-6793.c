//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_CUSTOMERS 100
#define NUM_PRODUCTS 50
#define MAX_PURCHASES 5

typedef struct {
    char name[100];
    int id;
    int purchases[MAX_PURCHASES];
    int num_purchases;
} Customer;

typedef struct {
    char name[100];
    int id;
    float price;
} Product;

int main() {
    Customer customers[NUM_CUSTOMERS];
    Product products[NUM_PRODUCTS];
    int customer_index, product_index;
    int purchase_index;

    // Initialize customers and products
    for (customer_index = 0; customer_index < NUM_CUSTOMERS; customer_index++) {
        customers[customer_index].id = customer_index;
        customers[customer_index].num_purchases = 0;
    }
    for (product_index = 0; product_index < NUM_PRODUCTS; product_index++) {
        products[product_index].id = product_index;
    }

    // Generate purchases
    for (customer_index = 0; customer_index < NUM_CUSTOMERS; customer_index++) {
        for (purchase_index = 0; purchase_index < MAX_PURCHASES; purchase_index++) {
            int product_id = rand() % NUM_PRODUCTS;
            customers[customer_index].purchases[purchase_index] = product_id;
            customers[customer_index].num_purchases++;
        }
    }

    // Print customer and product information
    for (customer_index = 0; customer_index < NUM_CUSTOMERS; customer_index++) {
        printf("Customer %d\n", customers[customer_index].id);
        for (purchase_index = 0; purchase_index < customers[customer_index].num_purchases; purchase_index++) {
            printf(" - Purchase %d: %s\n", purchase_index, products[customers[customer_index].purchases[purchase_index]].name);
        }
    }

    return 0;
}