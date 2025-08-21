//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item structure
struct Item {
    char name[50];
    float price;
    int quantity;
};

// Order structure
struct Order {
    struct Item items[100];
    int num_items;
    float total_price;
};

// Function to add an item to the order
void add_item(struct Order *order, char *name, float price, int quantity) {
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].price = price;
    order->items[order->num_items].quantity = quantity;
    order->num_items++;

    order->total_price += price * quantity;
}

// Function to calculate the total price of an item
float calculate_item_price(struct Item item) {
    return item.price * item.quantity;
}

// Function to print the order
void print_order(struct Order order) {
    printf("Order Details:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s\t%.2f\t%d\t%.2f\n", order.items[i].name, order.items[i].price, order.items[i].quantity, calculate_item_price(order.items[i]));
    }
    printf("Total Price: %.2f\n", order.total_price);
}

int main() {
    // Declare the order
    struct Order order;
    order.num_items = 0;
    order.total_price = 0.0;

    // Add items to the order
    add_item(&order, "Coffee", 1.50, 2);
    add_item(&order, "Tea", 1.20, 3);
    add_item(&order, "Sandwich", 4.50, 1);
    add_item(&order, "Cake", 2.50, 2);

    // Print the order
    print_order(order);

    return 0;
}