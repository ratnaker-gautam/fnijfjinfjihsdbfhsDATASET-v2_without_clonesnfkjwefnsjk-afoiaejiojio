//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Item structure
typedef struct Item {
    int id;
    char name[50];
    float price;
    int quantity;
} Item;

// Order structure
typedef struct Order {
    int id;
    Item items[100];
    int num_items;
    float total_price;
} Order;

// Function to create a new item
Item create_item(int id, char *name, float price, int quantity) {
    Item item;
    item.id = id;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    return item;
}

// Function to create a new order
Order create_order(int id) {
    Order order;
    order.id = id;
    order.num_items = 0;
    order.total_price = 0.0;
    return order;
}

// Function to add an item to an order
void add_item_to_order(Order *order, Item item) {
    order->items[order->num_items] = item;
    order->num_items++;
    order->total_price += item.price * item.quantity;
}

// Function to print an order
void print_order(Order order) {
    printf("Order ID: %d\n", order.id);
    printf("--------------------------------------------------------\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Price", "Quantity", "Total Price");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < order.num_items; i++) {
        Item item = order.items[i];
        printf("%-5d %-20s %-10.2f %-10d %-10.2f\n", item.id, item.name, item.price, item.quantity, item.price * item.quantity);
    }
    printf("--------------------------------------------------------\n");
    printf("Total Price: %.2f\n", order.total_price);
}

int main() {
    // Create a new order
    Order order = create_order(1);

    // Add items to the order
    Item item1 = create_item(1, "Coffee", 2.50, 2);
    add_item_to_order(&order, item1);

    Item item2 = create_item(2, "Tea", 1.50, 3);
    add_item_to_order(&order, item2);

    Item item3 = create_item(3, "Cake", 4.00, 1);
    add_item_to_order(&order, item3);

    // Print the order
    print_order(order);

    return 0;
}