//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void add_item(char name, int price, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].price = price;
    items[i].quantity = quantity;
}

// Function to calculate the total cost of an order
int calculate_total(int num_items) {
    int i = 0;
    int total_cost = 0;
    for (; i < num_items; i++) {
        total_cost += items[i].price * items[i].quantity;
    }
    return total_cost;
}

// Function to print the order
void print_order(int num_items) {
    int i = 0;
    printf("Order:\n");
    for (; i < num_items; i++) {
        printf("%s - %d units @ $%d = $%d\n", items[i].name, items[i].quantity, items[i].price, items[i].price * items[i].quantity);
    }
    printf("Total Cost: $%d\n", calculate_total(num_items));
}

int main() {
    // Add items to the array
    add_item("Coffee", 5, 2);
    add_item("Tea", 4, 1);
    add_item("Juice", 3, 3);
    add_item("Soda", 4, 0);

    // Print the order
    print_order(3);

    return 0;
}