//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store customer information
typedef struct customer {
    char name[20];
    char address[50];
    int phone;
} customer;

// Define a function to calculate the total cost of a beverage
int calculate_cost(char beverage) {
    switch (beverage) {
        case 'C':
            return 50;
        case 'F':
            return 60;
        case 'A':
            return 70;
        case 'T':
            return 80;
        default:
            return 0;
    }
}

// Define a function to generate a receipt
void generate_receipt(customer customer, int total_cost) {
    printf("----------------------------------------\n");
    printf("C Cafe Receipt\n");
    printf("----------------------------------------\n");
    printf("Customer Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Phone: %d\n", customer.phone);
    printf("Total Cost: $%d\n", total_cost);
    printf("----------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("Please come again soon!\n");
    printf("----------------------------------------\n");
}

int main() {
    // Create a customer structure
    customer customer1;
    strcpy(customer1.name, "John Doe");
    strcpy(customer1.address, "123 Main St.");
    customer1.phone = 5551234;

    // Calculate the total cost of the beverage
    int total_cost = calculate_cost('F');

    // Generate the receipt
    generate_receipt(customer1, total_cost);

    return 0;
}