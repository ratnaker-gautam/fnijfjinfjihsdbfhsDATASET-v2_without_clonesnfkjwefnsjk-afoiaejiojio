//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100

typedef struct customer {
    char name[50];
    int age;
} Customer;

typedef struct order {
    char product[50];
    int quantity;
} Order;

Customer customers[MAX_CUSTOMERS];
Order orders[MAX_ORDERS];

int main() {
    int i, j;
    srand(time(NULL));

    // Initialize customers
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        strcpy(customers[i].name, "Customer");
        customers[i].age = rand() % 100 + 1;
    }

    // Initialize orders
    for (j = 0; j < MAX_ORDERS; j++) {
        strcpy(orders[j].product, "Product");
        orders[j].quantity = rand() % 10 + 1;
    }

    // Simulate customer arrivals
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Customer %d has arrived!\n", i + 1);
        // Randomly select a product for the customer to order
        int product_idx = rand() % MAX_ORDERS + 1;
        orders[product_idx - 1].quantity++;
    }

    // Simulate order fulfillment
    for (j = 0; j < MAX_ORDERS; j++) {
        printf("Order %d has been fulfilled!\n", j + 1);
        // Randomly select a customer to fulfill the order for
        int customer_idx = rand() % MAX_CUSTOMERS + 1;
        orders[j].quantity--;
        customers[customer_idx - 1].age++;
    }

    // Print final customer and order statistics
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Customer %d has age %d\n", i + 1, customers[i].age);
    }

    for (j = 0; j < MAX_ORDERS; j++) {
        printf("Order %d has quantity %d\n", j + 1, orders[j].quantity);
    }

    return 0;
}