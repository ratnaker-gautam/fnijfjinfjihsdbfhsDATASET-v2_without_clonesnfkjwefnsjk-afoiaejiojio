//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESC_LENGTH 100

// Data types
typedef struct {
    char name[MAX_NAME_LENGTH];
    char desc[MAX_DESC_LENGTH];
    float price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

// Function prototypes
void add_item(Order *order, Item item);
void print_order(Order order);
float calculate_total_price(Order order);

// Main function
int main() {
    // Create a new order
    Order order;
    order.num_items = 0;
    order.total_price = 0.0;

    // Add items to the order
    Item item1;
    strcpy(item1.name, "Coffee");
    strcpy(item1.desc, "A hot cup of coffee");
    item1.price = 2.50;
    item1.quantity = 2;
    add_item(&order, item1);

    Item item2;
    strcpy(item2.name, "Tea");
    strcpy(item2.desc, "A hot cup of tea");
    item2.price = 1.50;
    item2.quantity = 1;
    add_item(&order, item2);

    Item item3;
    strcpy(item3.name, "Pastry");
    strcpy(item3.desc, "A delicious pastry");
    item3.price = 3.00;
    item3.quantity = 1;
    add_item(&order, item3);

    // Print the order
    print_order(order);

    // Calculate the total price
    float total_price = calculate_total_price(order);

    // Print the total price
    printf("Total price: $%.2f\n", total_price);

    return 0;
}

// Function to add an item to an order
void add_item(Order *order, Item item) {
    // Check if the order is full
    if (order->num_items >= MAX_ITEMS) {
        printf("Error: Order is full\n");
        return;
    }

    // Add the item to the order
    order->items[order->num_items] = item;
    order->num_items++;
}

// Function to print an order
void print_order(Order order) {
    printf("Order:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("  %s (%s) - $%.2f x %d = $%.2f\n",
            order.items[i].name, order.items[i].desc,
            order.items[i].price, order.items[i].quantity,
            order.items[i].price * order.items[i].quantity);
    }
}

// Function to calculate the total price of an order
float calculate_total_price(Order order) {
    float total_price = 0.0;
    for (int i = 0; i < order.num_items; i++) {
        total_price += order.items[i].price * order.items[i].quantity;
    }
    return total_price;
}