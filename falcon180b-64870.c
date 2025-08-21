//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 50

// Define the structure for an item
typedef struct {
    char name[50];
    float price;
} Item;

// Define the structure for an order
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to the order
void add_item(Order* order, char* name, float price) {
    int i;
    for (i = 0; i < order->num_items; i++) {
        if (strcmp(order->items[i].name, name) == 0) {
            // Item already exists in the order, update the quantity
            order->items[i].price += price;
            return;
        }
    }
    // Add the new item to the order
    strcpy(order->items[i].name, name);
    order->items[i].price = price;
    order->num_items++;
}

// Function to print the order
void print_order(Order* order) {
    int i;
    printf("Order:\n");
    for (i = 0; i < order->num_items; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
}

// Function to calculate the total price of the order
float calculate_total(Order* order) {
    int i;
    float total = 0.0;
    for (i = 0; i < order->num_items; i++) {
        total += order->items[i].price;
    }
    return total;
}

int main() {
    // Initialize the order
    Order order = {0};

    // Add some items to the order
    add_item(&order, "Coffee", 3.50);
    add_item(&order, "Cake", 4.99);

    // Print the order
    print_order(&order);

    // Calculate the total price of the order
    float total = calculate_total(&order);

    // Print the total price
    printf("Total price: $%.2f\n", total);

    return 0;
}