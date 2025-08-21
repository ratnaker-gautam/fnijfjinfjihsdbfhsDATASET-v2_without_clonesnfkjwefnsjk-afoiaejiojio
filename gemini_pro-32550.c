//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Item structure
typedef struct Item {
    int code;
    char name[50];
    float price;
} Item;

// Order structure
typedef struct Order {
    int table_no;
    Item items[10];
    int item_count;
    float total;
} Order;

// Function to add an item to an order
void add_item(Order *order, Item item) {
    order->items[order->item_count++] = item;
    order->total += item.price;
}

// Function to remove an item from an order
void remove_item(Order *order, int item_code) {
    for (int i = 0; i < order->item_count; i++) {
        if (order->items[i].code == item_code) {
            for (int j = i; j < order->item_count - 1; j++) {
                order->items[j] = order->items[j + 1];
            }
            order->item_count--;
            order->total -= order->items[i].price;
            break;
        }
    }
}

// Function to print an order
void print_order(Order order) {
    printf("\nTable No: %d\n", order.table_no);
    printf("--------------------------------------------------\n");
    printf("Item Code\tItem Name\tItem Price\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < order.item_count; i++) {
        printf("%d\t\t%s\t\t%.2f\n", order.items[i].code, order.items[i].name,
               order.items[i].price);
    }
    printf("--------------------------------------------------\n");
    printf("Total: %.2f\n", order.total);
}

// Main function
int main() {
    // Create a new order
    Order order;
    order.table_no = 1;
    order.item_count = 0;
    order.total = 0.0;

    // Add items to the order
    Item item1 = {1, "Coffee", 2.0};
    add_item(&order, item1);
    Item item2 = {2, "Tea", 1.5};
    add_item(&order, item2);
    Item item3 = {3, "Sandwich", 5.0};
    add_item(&order, item3);

    // Print the order
    print_order(order);

    // Remove an item from the order
    remove_item(&order, 2);

    // Print the order again
    print_order(order);

    return 0;
}