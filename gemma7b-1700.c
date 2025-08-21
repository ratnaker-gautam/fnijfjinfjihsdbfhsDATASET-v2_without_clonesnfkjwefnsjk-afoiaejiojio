//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a bill item
typedef struct bill_item {
    char name[50];
    int quantity;
    float price;
} bill_item;

// Define the function to calculate the total cost of a bill
float calculate_total_cost(bill_item items[], int num_items) {
    float total_cost = 0.0f;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].quantity * items[i].price;
    }
    return total_cost;
}

// Define the function to print the bill
void print_bill(bill_item items[], int num_items) {
    printf("------------------------------------------------------------------------\n");
    printf("Bill Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d @ %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("\nTotal Cost: %.2f\n", calculate_total_cost(items, num_items));
    printf("------------------------------------------------------------------------\n");
}

int main() {
    // Create an array of bill items
    bill_item items[] = {
        {"Coffee", 2, 3.50},
        {"Tea", 1, 2.50},
        {"Juice", 3, 4.00}
    };

    // Calculate the total cost of the bill
    float total_cost = calculate_total_cost(items, 3);

    // Print the bill
    print_bill(items, 3);

    // Print the total cost
    printf("Total Cost: %.2f\n", total_cost);

    return 0;
}