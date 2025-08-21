//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
// Cafe Billing System

#include <stdio.h>
#include <string.h>

// Define the structure for a customer
typedef struct {
    char name[50];
    int table_num;
    float total_bill;
} Customer;

// Define the structure for a menu item
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure for a bill
typedef struct {
    Customer customer;
    MenuItem items[10];
    int num_items;
    float total_bill;
} Bill;

// Define a function to print a customer's name and table number
void print_customer(Customer *cust) {
    printf("%s (table %d)\n", cust->name, cust->table_num);
}

// Define a function to print a menu item
void print_menu_item(MenuItem *item) {
    printf("%s - $%.2f\n", item->name, item->price);
}

// Define a function to print a bill
void print_bill(Bill *bill) {
    printf("Customer: ");
    print_customer(&bill->customer);
    printf("Total Bill: $%.2f\n", bill->total_bill);
    printf("Items:\n");
    for (int i = 0; i < bill->num_items; i++) {
        print_menu_item(&bill->items[i]);
    }
}

// Define a function to calculate the total bill
float calculate_total_bill(Bill *bill) {
    float total = 0;
    for (int i = 0; i < bill->num_items; i++) {
        total += bill->items[i].price;
    }
    return total;
}

// Define a function to add a menu item to a bill
void add_menu_item(Bill *bill, MenuItem *item) {
    bill->items[bill->num_items] = *item;
    bill->num_items++;
    bill->total_bill += item->price;
}

int main() {
    // Initialize a customer
    Customer customer = {"John Doe", 1, 0};

    // Initialize a menu item
    MenuItem menu_item = {"Coffee", 2.50};

    // Initialize a bill
    Bill bill = {customer, {0}, 0, 0};

    // Add the menu item to the bill
    add_menu_item(&bill, &menu_item);

    // Print the bill
    print_bill(&bill);

    // Calculate the total bill
    bill.total_bill = calculate_total_bill(&bill);

    // Print the total bill
    printf("Total Bill: $%.2f\n", bill.total_bill);

    return 0;
}