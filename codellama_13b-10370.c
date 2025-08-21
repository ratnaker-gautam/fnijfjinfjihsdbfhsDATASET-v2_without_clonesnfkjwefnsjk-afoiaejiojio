//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: statistical
/*
* C Cafe Billing System
*
* This program will calculate the total cost of an order and provide a bill for the customer.
*
* Input:
* - Order details (menu items, quantities, etc.)
* - Customer name and address
*
* Output:
* - Bill with total cost and order details
*/

#include <stdio.h>
#include <stdlib.h>

#define TAX_RATE 0.085

// Structures to store order details
typedef struct {
    char name[30];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[30];
    char address[50];
} Customer;

// Function to calculate total cost of an order
float calculate_total_cost(Item items[], int n) {
    float total = 0.0;
    for (int i = 0; i < n; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

// Function to print a bill for the customer
void print_bill(Item items[], int n, Customer customer, float total_cost) {
    printf("==========================================\n");
    printf("Cafe Billing System\n");
    printf("------------------------------------------\n");
    printf("Customer Name: %s\n", customer.name);
    printf("Customer Address: %s\n", customer.address);
    printf("------------------------------------------\n");
    printf("Order Details:\n");
    for (int i = 0; i < n; i++) {
        printf("%s x %d @ $%.2f = $%.2f\n", items[i].name, items[i].quantity, items[i].price, items[i].quantity * items[i].price);
    }
    printf("------------------------------------------\n");
    printf("Total Cost: $%.2f\n", total_cost);
    printf("Tax: $%.2f\n", TAX_RATE * total_cost);
    printf("------------------------------------------\n");
    printf("Total Due: $%.2f\n", total_cost + TAX_RATE * total_cost);
    printf("==========================================\n");
}

int main() {
    // Menu items
    Item items[] = {
        {"Coffee", 2, 3.00},
        {"Tea", 1, 2.50},
        {"Cake", 1, 5.00},
        {"Sandwich", 1, 4.50}
    };

    // Customer details
    Customer customer = {"John Doe", "123 Main St"};

    // Calculate total cost of the order
    float total_cost = calculate_total_cost(items, sizeof(items) / sizeof(Item));

    // Print the bill for the customer
    print_bill(items, sizeof(items) / sizeof(Item), customer, total_cost);

    return 0;
}