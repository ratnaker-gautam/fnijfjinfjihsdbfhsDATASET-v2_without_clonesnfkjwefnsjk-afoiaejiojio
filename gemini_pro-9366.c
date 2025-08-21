//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store item details
typedef struct item {
    char name[50];
    float price;
    int quantity;
} item;

// Function to add an item to the bill
void add_item(item *bill, char *name, float price, int quantity) {
    strcpy(bill->name, name);
    bill->price = price;
    bill->quantity = quantity;
}

// Function to calculate the total bill amount
float calculate_total(item *bill, int num_items) {
    float total = 0;
    for (int i = 0; i < num_items; i++) {
        total += bill[i].price * bill[i].quantity;
    }
    return total;
}

// Function to print the bill
void print_bill(item *bill, int num_items) {
    printf("Cafe Billing System\n");
    printf("--------------------\n");
    printf("Item Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\t%d\n", bill[i].name, bill[i].price, bill[i].quantity);
    }
    printf("--------------------\n");
    printf("Total: %.2f\n", calculate_total(bill, num_items));
}

// Main function
int main() {
    // Initialize the bill
    item bill[50];
    int num_items = 0;

    // Add items to the bill
    add_item(&bill[num_items++], "Coffee", 2.50, 2);
    add_item(&bill[num_items++], "Tea", 1.50, 1);
    add_item(&bill[num_items++], "Cake", 3.00, 1);

    // Print the bill
    print_bill(bill, num_items);

    return 0;
}