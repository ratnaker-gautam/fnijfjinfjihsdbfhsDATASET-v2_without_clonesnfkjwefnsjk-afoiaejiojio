//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for a customer
typedef struct Customer {
    char name[50];
    char address[100];
    char phone[20];
} Customer;

// Define a structure for an item
typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

// Function to calculate the total cost of an item
double calculateTotalCost(Item item) {
    return item.quantity * item.price;
}

// Function to calculate the total cost of a customer's order
double calculateTotalOrderCost(Customer customer, Item item) {
    double totalCost = 0;
    totalCost = calculateTotalCost(item);
    return totalCost;
}

// Function to generate a bill
void generateBill(Customer customer, Item item) {
    printf("----------------------------------------------------------------\n");
    printf("Bill\n");
    printf("----------------------------------------------------------------\n");
    printf("Customer Name: %s\n", customer.name);
    printf("Customer Address: %s\n", customer.address);
    printf("Customer Phone: %s\n", customer.phone);
    printf("Item Name: %s\n", item.name);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: %.2lf\n", item.price);
    printf("Total Cost: %.2lf\n", calculateTotalOrderCost(customer, item));
    printf("----------------------------------------------------------------\n");
}

int main() {
    // Create a customer
    Customer customer;
    strcpy(customer.name, "John Doe");
    strcpy(customer.address, "123 Main St.");
    strcpy(customer.phone, "555-123-4567");

    // Create an item
    Item item;
    strcpy(item.name, "Coffee");
    item.quantity = 2;
    item.price = 2.50;

    // Generate the bill
    generateBill(customer, item);

    return 0;
}