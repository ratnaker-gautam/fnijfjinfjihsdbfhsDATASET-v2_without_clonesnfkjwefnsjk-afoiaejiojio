//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: Donald Knuth
/*
 * Donald Knuth-style C Cafe Billing System
 */

#include <stdio.h>
#include <string.h>

// Define the menu items
#define ITEM_COFFEE 1
#define ITEM_ESPRESSO 2
#define ITEM_LATTE 3
#define ITEM_CAPPUCCINO 4
#define ITEM_MUFFIN 5
#define ITEM_BAGEL 6
#define ITEM_SANDWICH 7
#define ITEM_SALAD 8

// Define the prices
#define PRICE_COFFEE 2.50
#define PRICE_ESPRESSO 3.00
#define PRICE_LATTE 4.50
#define PRICE_CAPPUCCINO 5.00
#define PRICE_MUFFIN 1.50
#define PRICE_BAGEL 2.00
#define PRICE_SANDWICH 3.50
#define PRICE_SALAD 4.00

// Define the discounts
#define DISCOUNT_COFFEE 0.25
#define DISCOUNT_ESPRESSO 0.20
#define DISCOUNT_LATTE 0.30
#define DISCOUNT_CAPPUCCINO 0.25
#define DISCOUNT_MUFFIN 0.10
#define DISCOUNT_BAGEL 0.15
#define DISCOUNT_SANDWICH 0.20
#define DISCOUNT_SALAD 0.25

// Define the customer struct
typedef struct {
    char name[20];
    int item;
    int quantity;
    float price;
    float discount;
} customer_t;

// Define the function to calculate the total price
float calculate_total_price(customer_t customer) {
    return customer.quantity * customer.price * (1 - customer.discount);
}

int main() {
    // Initialize the customer
    customer_t customer;
    strcpy(customer.name, "John Doe");
    customer.item = ITEM_COFFEE;
    customer.quantity = 1;
    customer.price = PRICE_COFFEE;
    customer.discount = DISCOUNT_COFFEE;

    // Print the receipt
    printf("Name: %s\n", customer.name);
    printf("Item: %d\n", customer.item);
    printf("Quantity: %d\n", customer.quantity);
    printf("Price: %.2f\n", customer.price);
    printf("Discount: %.2f\n", customer.discount);
    printf("Total Price: %.2f\n", calculate_total_price(customer));

    return 0;
}