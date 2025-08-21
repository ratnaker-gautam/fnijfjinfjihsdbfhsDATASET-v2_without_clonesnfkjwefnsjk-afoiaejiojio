//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Struct to hold item information
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

// Struct to hold customer order information
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to the order
void add_item(Order* order, char* name, float price) {
    // Check if there is space for another item
    if (order->num_items >= MAX_ITEMS) {
        printf("Error: Order is full.\n");
        return;
    }

    // Add the item to the order
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].price = price;
    order->num_items++;
}

// Function to print the order
void print_order(Order* order) {
    printf("Order:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    printf("\nTotal: $%.2f\n", order->items[0].price * order->num_items);
}

// Function to calculate the total price of the order
float calculate_total(Order* order) {
    return order->items[0].price * order->num_items;
}

// Main function
int main() {
    // Initialize the order
    Order order = {0};

    // Add items to the order
    add_item(&order, "Coffee", 3.50);
    add_item(&order, "Cake", 5.00);

    // Print the order
    print_order(&order);

    // Calculate the total price of the order
    float total = calculate_total(&order);

    // Print the total price
    printf("Total price: $%.2f\n", total);

    return 0;
}