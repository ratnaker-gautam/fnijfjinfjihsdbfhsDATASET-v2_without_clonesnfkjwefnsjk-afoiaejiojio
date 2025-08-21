//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item information
typedef struct item {
    char name[50];
    int quantity;
    float price;
} item_t;

// Define a function to calculate total cost
float calculate_total_cost(item_t *items, int num_items) {
    float total_cost = 0;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].quantity * items[i].price;
    }
    return total_cost;
}

// Define a function to print invoice
void print_invoice(item_t *items, int num_items) {
    printf("------------------------------------------------------------------------\n");
    printf("C Cafe Invoice\n");
    printf("------------------------------------------------------------------------\n");
    printf("Item Name\t\tQuantity\t\tPrice\t\tTotal Cost\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t\t%d\t\t%.2f\t\t%.2f\n", items[i].name, items[i].quantity, items[i].price, items[i].quantity * items[i].price);
    }
    printf("------------------------------------------------------------------------\n");
    printf("Total Cost:\t\t\t\t%.2f\n", calculate_total_cost(items, num_items));
    printf("------------------------------------------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("------------------------------------------------------------------------\n");
}

int main() {
    // Define an array of items
    item_t items[] = {
        {"Coffee", 2, 5.0},
        {"Tea", 1, 3.0},
        {"Juice", 3, 4.0}
    };

    // Calculate the total cost
    float total_cost = calculate_total_cost(items, 3);

    // Print the invoice
    print_invoice(items, 3);

    // Print the total cost
    printf("Total Cost: %.2f\n", total_cost);

    return 0;
}