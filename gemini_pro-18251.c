//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a menu item
typedef struct MenuItem {
    char name[50];
    float price;
} MenuItem;

// Define the structure of an order item
typedef struct OrderItem {
    MenuItem item;
    int quantity;
} OrderItem;

// Define the structure of an order
typedef struct Order {
    OrderItem items[100];
    int numItems;
    float total;
} Order;

// Function to create a new menu item
MenuItem createMenuItem(char *name, float price) {
    MenuItem item;
    strcpy(item.name, name);
    item.price = price;
    return item;
}

// Function to create a new order item
OrderItem createOrderItem(MenuItem item, int quantity) {
    OrderItem orderItem;
    orderItem.item = item;
    orderItem.quantity = quantity;
    return orderItem;
}

// Function to create a new order
Order createOrder() {
    Order order;
    order.numItems = 0;
    order.total = 0;
    return order;
}

// Function to add an item to an order
void addOrderItem(Order *order, OrderItem item) {
    order->items[order->numItems] = item;
    order->numItems++;
    order->total += item.item.price * item.quantity;
}

// Function to print an order
void printOrder(Order order) {
    printf("Order Summary:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s x %d = %.2f\n", order.items[i].item.name, order.items[i].quantity, order.items[i].item.price * order.items[i].quantity);
    }
    printf("Total: %.2f\n", order.total);
}

// Function to get the user's input
int getInput(char *prompt) {
    int input;
    printf("%s", prompt);
    scanf("%d", &input);
    return input;
}

// Main function
int main() {
    // Create a menu of items
    MenuItem items[] = {
        createMenuItem("Coffee", 2.50),
        createMenuItem("Tea", 1.50),
        createMenuItem("Soda", 1.75),
        createMenuItem("Water", 1.00),
        createMenuItem("Juice", 2.00),
        createMenuItem("Cake", 3.00),
        createMenuItem("Pie", 3.50),
        createMenuItem("Cookie", 1.25),
        createMenuItem("Muffin", 2.25),
        createMenuItem("Bagel", 2.75)
    };

    // Create an order
    Order order = createOrder();

    // Get the user's input
    int choice;
    do {
        printf("Menu:\n");
        for (int i = 0; i < 10; i++) {
            printf("%d. %s - %.2f\n", i + 1, items[i].name, items[i].price);
        }
        printf("11. Quit\n");
        choice = getInput("Enter your choice: ");

        switch (choice) {
            case 1:
                addOrderItem(&order, createOrderItem(items[0], getInput("Enter quantity: ")));
                break;
            case 2:
                addOrderItem(&order, createOrderItem(items[1], getInput("Enter quantity: ")));
                break;
            case 3:
                addOrderItem(&order, createOrderItem(items[2], getInput("Enter quantity: ")));
                break;
            case 4:
                addOrderItem(&order, createOrderItem(items[3], getInput("Enter quantity: ")));
                break;
            case 5:
                addOrderItem(&order, createOrderItem(items[4], getInput("Enter quantity: ")));
                break;
            case 6:
                addOrderItem(&order, createOrderItem(items[5], getInput("Enter quantity: ")));
                break;
            case 7:
                addOrderItem(&order, createOrderItem(items[6], getInput("Enter quantity: ")));
                break;
            case 8:
                addOrderItem(&order, createOrderItem(items[7], getInput("Enter quantity: ")));
                break;
            case 9:
                addOrderItem(&order, createOrderItem(items[8], getInput("Enter quantity: ")));
                break;
            case 10:
                addOrderItem(&order, createOrderItem(items[9], getInput("Enter quantity: ")));
                break;
        }
    } while (choice != 11);

    // Print the order
    printOrder(order);

    return 0;
}