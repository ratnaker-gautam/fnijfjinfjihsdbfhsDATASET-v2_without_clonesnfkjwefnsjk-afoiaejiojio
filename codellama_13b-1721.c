//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the structure for the menu items
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure for the order
typedef struct {
    MenuItem* items[100];
    int num_items;
    float total;
} Order;

// Function to print the menu
void print_menu(MenuItem* menu, int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

// Function to handle the order
void handle_order(Order* order, MenuItem* menu, int num_items) {
    // Print the menu
    print_menu(menu, num_items);

    // Ask the user to enter their order
    printf("Enter your order: ");
    fgets(order->items, 100, stdin);

    // Calculate the total cost of the order
    for (int i = 0; i < order->num_items; i++) {
        order->total += menu[i].price;
    }

    // Print the total cost of the order
    printf("Total: $%.2f\n", order->total);
}

int main() {
    // Define the menu items
    MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Cappuccino", 3.50},
        {"Espresso", 3.00},
        {"Latte", 4.50},
        {"Mocha", 5.00}
    };
    int num_items = sizeof(menu) / sizeof(MenuItem);

    // Define the order
    Order order;
    order.num_items = 0;
    order.total = 0.0;

    // Handle the order
    handle_order(&order, menu, num_items);

    return 0;
}