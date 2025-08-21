//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure for an order item
typedef struct {
    char name[50];
    float price;
    int quantity;
} OrderItem;

// Define the structure for an order
typedef struct {
    int numItems;
    OrderItem items[MAX_ITEMS];
} Order;

// Function to add an item to the order
void addItem(Order* order, char* name, float price, int quantity) {
    if (order->numItems >= MAX_ITEMS) {
        printf("Error: Cannot add more than %d items to the order.\n", MAX_ITEMS);
        return;
    }

    strcpy(order->items[order->numItems].name, name);
    order->items[order->numItems].price = price;
    order->items[order->numItems].quantity = quantity;

    order->numItems++;
}

// Function to calculate the total cost of the order
float calculateTotal(Order* order) {
    float total = 0.0;

    for (int i = 0; i < order->numItems; i++) {
        total += order->items[i].price * order->items[i].quantity;
    }

    return total;
}

// Function to display the order details
void displayOrder(Order* order) {
    printf("Order Details:\n");
    printf("-----------------\n");

    for (int i = 0; i < order->numItems; i++) {
        printf("Item %d: %s - $%.2f - %d units\n", i+1, order->items[i].name, order->items[i].price, order->items[i].quantity);
    }

    printf("\nTotal cost: $%.2f\n", calculateTotal(order));
}

int main() {
    // Initialize the order
    Order order = {0};

    // Add items to the order
    addItem(&order, "Coffee", 2.50, 2);
    addItem(&order, "Cake", 3.99, 1);

    // Display the order details
    displayOrder(&order);

    return 0;
}