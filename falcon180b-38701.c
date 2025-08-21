//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 100

// Define the structure of an item in the menu
typedef struct {
    char name[50];
    double price;
} Item;

// Define the structure of an order
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to an order
void add_item(Order* order, Item item) {
    if (order->num_items >= MAX_ITEMS) {
        printf("Sorry, you can only order up to %d items.\n", MAX_ITEMS);
        return;
    }
    order->items[order->num_items] = item;
    order->num_items++;
}

// Function to calculate the total price of an order
double calculate_total(Order order) {
    double total = 0;
    for (int i = 0; i < order.num_items; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Function to print the details of an order
void print_order(Order order) {
    printf("Order details:\n");
    printf("--------------------\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total price: $%.2f\n", calculate_total(order));
}

// Function to generate a random order
void generate_order(Order* order) {
    srand(time(NULL));
    for (int i = 0; i < rand() % (MAX_ITEMS - 1) + 1; i++) {
        Item item;
        strcpy(item.name, "Item ");
        sprintf(&item.name[5], "%d", i + 1);
        item.price = rand() % 100 + 1;
        add_item(order, item);
    }
}

// Main function
int main() {
    Order order;
    generate_order(&order);
    print_order(order);
    return 0;
}