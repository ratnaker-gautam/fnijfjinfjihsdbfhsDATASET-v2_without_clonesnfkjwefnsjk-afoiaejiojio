//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information about a customer
typedef struct {
    char name[50];
    int table_num;
    int total_bill;
    int tip;
} customer_t;

// Structure to store information about a menu item
typedef struct {
    char name[50];
    double price;
} menu_item_t;

// Array of menu items
menu_item_t menu_items[] = {
    {"Coffee", 3.0},
    {"Tea", 2.5},
    {"Cappuccino", 4.0},
    {"Latte", 4.5},
    {"Mocha", 5.0},
    {"Espresso", 3.5}
};

// Number of menu items
const int num_menu_items = sizeof(menu_items) / sizeof(menu_item_t);

// Function to calculate the total bill for a customer
int calculate_total_bill(customer_t *customer, int num_items, double *prices) {
    int total_bill = 0;
    for (int i = 0; i < num_items; i++) {
        total_bill += prices[i] * customer->table_num;
    }
    return total_bill;
}

// Function to display the bill for a customer
void display_bill(customer_t *customer, int num_items, double *prices) {
    printf("Customer: %s\n", customer->name);
    printf("Table Number: %d\n", customer->table_num);
    printf("Total Bill: $%.2f\n", calculate_total_bill(customer, num_items, prices));
    printf("Tip: $%.2f\n", customer->tip);
}

// Main function
int main() {
    // Create a customer
    customer_t customer = {"John Doe", 3, 15, 0};

    // Calculate the total bill
    double prices[num_menu_items];
    for (int i = 0; i < num_menu_items; i++) {
        prices[i] = menu_items[i].price;
    }
    customer.total_bill = calculate_total_bill(&customer, num_menu_items, prices);

    // Display the bill
    display_bill(&customer, num_menu_items, prices);

    return 0;
}