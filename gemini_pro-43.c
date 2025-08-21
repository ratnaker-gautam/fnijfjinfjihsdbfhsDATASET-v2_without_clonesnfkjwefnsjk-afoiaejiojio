//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Structure to store item details
typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

// Structure to store order details
typedef struct Order {
    int order_id;
    char customer_name[20];
    Item items[10];
    int num_items;
    int total_price;
} Order;

// Function to create a new item
Item create_item(char *name, int price, int quantity) {
    Item item;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    return item;
}

// Function to create a new order
Order create_order(int order_id, char *customer_name) {
    Order order;
    order.order_id = order_id;
    strcpy(order.customer_name, customer_name);
    order.num_items = 0;
    order.total_price = 0;
    return order;
}

// Function to add an item to an order
void add_item_to_order(Order *order, Item item) {
    order->items[order->num_items] = item;
    order->num_items++;
    order->total_price += item.price * item.quantity;
}

// Function to print the order details
void print_order(Order order) {
    printf("Order ID: %d\n", order.order_id);
    printf("Customer Name: %s\n", order.customer_name);
    printf("Items:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("\t%s\t%d\t%d\n", order.items[i].name, order.items[i].price, order.items[i].quantity);
    }
    printf("Total Price: %d\n", order.total_price);
}

int main() {
    // Create a few items
    Item item1 = create_item("Coffee", 10, 2);
    Item item2 = create_item("Tea", 15, 1);
    Item item3 = create_item("Cake", 20, 1);

    // Create a new order
    Order order = create_order(1, "John Doe");

    // Add the items to the order
    add_item_to_order(&order, item1);
    add_item_to_order(&order, item2);
    add_item_to_order(&order, item3);

    // Print the order details
    print_order(order);

    return 0;
}