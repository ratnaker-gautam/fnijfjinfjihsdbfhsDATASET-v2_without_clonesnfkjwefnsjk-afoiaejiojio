//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the inventory structure
typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

// Define the customer structure
typedef struct Customer {
    char name[20];
    char address[50];
    int phone_number;
} Customer;

// Create a list of items
Item items[] = {
    {"Water", 10, 2.50},
    {"Food", 5, 4.00},
    {"Weapons", 2, 6.00},
    {"Medications", 3, 8.00}
};

// Create a list of customers
Customer customers[] = {
    {"John Doe", "123 Main St.", 5551234},
    {"Jane Doe", "456 Oak Ave.", 5552468},
    {"Bob Smith", "789 Oak St.", 5553692}
};

// Function to calculate the total cost of an order
double calculate_total_cost(Item items[], int num_items) {
    double total_cost = 0.0;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].quantity * items[i].price;
    }
    return total_cost;
}

// Function to print an invoice
void print_invoice(Customer customer, Item items[], int num_items, double total_cost) {
    printf("-----------------------------------------------------------------------\n");
    printf("C Cafe Invoice\n");
    printf("-----------------------------------------------------------------------\n");
    printf("Customer Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Phone Number: %d\n", customer.phone_number);
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d @ $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("Total Cost: $%.2lf\n", total_cost);
    printf("-----------------------------------------------------------------------\n");
}

int main() {
    // Create an order
    Item order[] = {
        {"Water", 2},
        {"Food", 3},
        {"Weapons", 1}
    };

    // Calculate the total cost of the order
    double total_cost = calculate_total_cost(order, 3);

    // Print the invoice
    print_invoice(customers[0], order, 3, total_cost);

    return 0;
}