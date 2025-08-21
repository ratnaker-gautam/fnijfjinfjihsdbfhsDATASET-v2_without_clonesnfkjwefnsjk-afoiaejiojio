//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
// C Billing System for a Post-Apocalyptic Cafe

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Struct for items on the menu
typedef struct {
    char name[30];
    int price;
} menu_item;

// Struct for a customer order
typedef struct {
    int num_items;
    menu_item* items[10];
} order;

// Function to print the menu
void print_menu(menu_item* menu, int num_items) {
    printf("--- MENU ---\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - $%d\n", menu[i].name, menu[i].price);
    }
    printf("\n");
}

// Function to print the order
void print_order(order* order) {
    printf("--- ORDER ---\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s - $%d\n", order->items[i]->name, order->items[i]->price);
    }
    printf("\n");
}

// Function to calculate the total cost of an order
int calculate_total(order* order) {
    int total = 0;
    for (int i = 0; i < order->num_items; i++) {
        total += order->items[i]->price;
    }
    return total;
}

// Function to process an order
void process_order(order* order, menu_item* menu, int num_items) {
    // Print the menu
    print_menu(menu, num_items);

    // Print the order
    print_order(order);

    // Calculate the total cost
    int total = calculate_total(order);

    // Print the total cost
    printf("Total: $%d\n", total);

    // Print a receipt
    printf("Thank you for your order! Your receipt is below:\n");
    printf("--- RECEIPT ---\n");
    printf("Order Number: %d\n", order->num_items);
    printf("Date: %s\n", __DATE__);
    printf("Time: %s\n", __TIME__);
    printf("Total: $%d\n", total);
    printf("--- END OF RECEIPT ---\n");
}

int main() {
    // Create the menu
    menu_item menu[] = {
        { "Coffee", 5 },
        { "Tea", 3 },
        { "Sandwich", 10 },
        { "Salad", 8 },
        { "Soup", 6 }
    };

    // Create the order
    order order;
    order.num_items = 2;
    order.items[0] = &menu[0];
    order.items[1] = &menu[1];

    // Process the order
    process_order(&order, menu, 5);

    return 0;
}