//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct {
    char name[50];
    float price;
} Item;

// Define the structure of an order
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to an order
void add_item(Order* order, char* name, float price) {
    if (order->num_items >= MAX_ITEMS) {
        printf("Error: Order is full.\n");
        return;
    }
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].price = price;
    order->num_items++;
}

// Function to print an order
void print_order(Order* order) {
    printf("Order:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
}

// Function to calculate the total price of an order
float calculate_total(Order* order) {
    float total = 0.0;
    for (int i = 0; i < order->num_items; i++) {
        total += order->items[i].price;
    }
    return total;
}

int main() {
    // Initialize an order
    Order order = {0};

    // Add items to the order
    add_item(&order, "Coffee", 2.99);
    add_item(&order, "Pastry", 3.49);

    // Print the order
    print_order(&order);

    // Calculate the total price of the order
    float total = calculate_total(&order);

    // Print the total price
    printf("Total price: $%.2f\n", total);

    return 0;
}