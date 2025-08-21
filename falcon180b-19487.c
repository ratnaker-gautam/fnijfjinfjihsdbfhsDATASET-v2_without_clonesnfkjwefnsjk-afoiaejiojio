//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the structure of a menu item
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure of a customer order
typedef struct {
    int numItems;
    MenuItem items[10];
} Order;

// Define the structure of a table
typedef struct {
    int numOrders;
    Order orders[10];
} Table;

// Function to initialize a table with empty orders
void initTable(Table* table) {
    table->numOrders = 0;
    for (int i = 0; i < 10; i++) {
        table->orders[i].numItems = 0;
    }
}

// Function to add an item to an order
void addItem(Order* order, MenuItem item) {
    if (order->numItems < 10) {
        order->items[order->numItems++] = item;
    }
}

// Function to calculate the total price of an order
float calcTotal(Order order) {
    float total = 0.0;
    for (int i = 0; i < order.numItems; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Function to print an order
void printOrder(Order order) {
    printf("Order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", calcTotal(order));
}

// Function to print a table
void printTable(Table table) {
    for (int i = 0; i < table.numOrders; i++) {
        printf("Table %d:\n", i+1);
        printOrder(table.orders[i]);
        printf("\n");
    }
}

int main() {
    // Initialize the menu items
    MenuItem menuItems[] = {{"Coffee", 2.50}, {"Tea", 1.75}, {"Cake", 3.25}, {"Sandwich", 4.50}};
    int numMenuItems = sizeof(menuItems)/sizeof(MenuItem);

    // Initialize the tables
    Table tables[10];
    for (int i = 0; i < 10; i++) {
        initTable(&tables[i]);
    }

    // Main loop
    while (1) {
        // Print the menu
        printf("Menu:\n");
        for (int i = 0; i < numMenuItems; i++) {
            printf("%d. %s - $%.2f\n", i+1, menuItems[i].name, menuItems[i].price);
        }

        // Get the customer's order
        int choice;
        scanf("%d", &choice);
        if (choice < 1 || choice > numMenuItems) {
            printf("Invalid choice.\n");
            continue;
        }
        MenuItem item = menuItems[choice-1];

        // Get the table number
        int tableNum;
        printf("Table number: ");
        scanf("%d", &tableNum);
        if (tableNum < 1 || tableNum > 10) {
            printf("Invalid table number.\n");
            continue;
        }

        // Add the item to the order
        Table* table = &tables[tableNum-1];
        for (int i = 0; i < table->numOrders; i++) {
            if (table->orders[i].numItems == 0) {
                addItem(&table->orders[i], item);
                break;
            }
        }

        // Print the updated order
        printOrder(table->orders[--table->numOrders]);
    }

    return 0;
}