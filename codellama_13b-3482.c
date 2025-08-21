//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store the bill details
struct Bill {
    int order_id;
    char customer_name[50];
    char item_name[50];
    int quantity;
    float price;
};

// Function to calculate the total bill amount
float calculate_bill_amount(struct Bill* bill) {
    return bill->quantity * bill->price;
}

// Function to print the bill
void print_bill(struct Bill* bill) {
    printf("-------------------------------------------------\n");
    printf("Order ID: %d\n", bill->order_id);
    printf("Customer Name: %s\n", bill->customer_name);
    printf("Item Name: %s\n", bill->item_name);
    printf("Quantity: %d\n", bill->quantity);
    printf("Price: %.2f\n", bill->price);
    printf("Total Amount: %.2f\n", calculate_bill_amount(bill));
    printf("-------------------------------------------------\n");
}

// Main function
int main() {
    // Create a bill
    struct Bill bill1;
    bill1.order_id = 1234;
    strcpy(bill1.customer_name, "John Doe");
    strcpy(bill1.item_name, "Coffee");
    bill1.quantity = 2;
    bill1.price = 5.00;

    // Print the bill
    print_bill(&bill1);

    // Create another bill
    struct Bill bill2;
    bill2.order_id = 5678;
    strcpy(bill2.customer_name, "Jane Doe");
    strcpy(bill2.item_name, "Tea");
    bill2.quantity = 1;
    bill2.price = 3.50;

    // Print the bill
    print_bill(&bill2);

    return 0;
}