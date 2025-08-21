//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: secure
// Billing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define struct for billing information
typedef struct {
    char name[256];
    char address[256];
    char phone[256];
    int table_number;
    int item_count;
    float total_cost;
} BillingInfo;

// Function to add item to billing information
void addItem(BillingInfo* info, const char* item_name, float item_cost) {
    info->item_count++;
    info->total_cost += item_cost;
}

// Function to display billing information
void displayBilling(BillingInfo* info) {
    printf("Billing Information:\n");
    printf("Name: %s\n", info->name);
    printf("Address: %s\n", info->address);
    printf("Phone: %s\n", info->phone);
    printf("Table Number: %d\n", info->table_number);
    printf("Item Count: %d\n", info->item_count);
    printf("Total Cost: %.2f\n", info->total_cost);
}

// Main function
int main() {
    // Initialize billing information
    BillingInfo info;
    strcpy(info.name, "John Doe");
    strcpy(info.address, "123 Main St");
    strcpy(info.phone, "555-555-5555");
    info.table_number = 10;
    info.item_count = 0;
    info.total_cost = 0.00;

    // Add items to billing information
    addItem(&info, "Coffee", 3.00);
    addItem(&info, "Sandwich", 5.00);
    addItem(&info, "Cake", 8.00);

    // Display billing information
    displayBilling(&info);

    return 0;
}