//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100

// Structure to store customer information
typedef struct {
    char name[50];
    char address[100];
    int age;
} customer_t;

// Structure to store order information
typedef struct {
    char food_name[50];
    int quantity;
} order_t;

// Array to store customer information
customer_t customers[MAX_CUSTOMERS];

// Array to store order information
order_t orders[MAX_ORDERS];

// Function to read customer information
void read_customer(customer_t *cust) {
    printf("Welcome to the Happy Burger joint! What's your name? ");
    scanf("%s", cust->name);
    printf("How old are you? ");
    scanf("%d", &cust->age);
    printf("What's your address? ");
    gets(cust->address);
}

// Function to read order information
void read_order(order_t *ord) {
    printf("What would you like to order? ");
    gets(ord->food_name);
    printf("How many would you like? ");
    scanf("%d", &ord->quantity);
}

// Function to handle customer orders
void handle_order(customer_t *cust, order_t *ord) {
    // Calculate the total cost of the order
    int total = ord->quantity * atoi(ord->food_name);

    // Print the order and total cost
    printf("Order received from %s! Your total is %d\n", cust->name, total);
}

int main() {
    // Initialize the arrays
    int i, j;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        memset(customers[i].name, 0, 50);
        memset(customers[i].address, 0, 100);
        customers[i].age = 0;
    }
    for (j = 0; j < MAX_ORDERS; j++) {
        memset(orders[j].food_name, 0, 50);
        orders[j].quantity = 0;
    }

    // Read customer information
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        read_customer(&customers[i]);
    }

    // Read order information
    for (j = 0; j < MAX_ORDERS; j++) {
        read_order(&orders[j]);
    }

    // Handle customer orders
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        for (j = 0; j < MAX_ORDERS; j++) {
            handle_order(&customers[i], &orders[j]);
        }
    }

    return 0;
}