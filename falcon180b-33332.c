//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Struct to hold item information
typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} item_t;

// Function to add an item to the list
void add_item(item_t* items, int num_items, char* name, double price, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    items[num_items].price = price;
    items[num_items].quantity = quantity;

    num_items++;
}

// Function to calculate the total cost of items
double calculate_total(item_t* items, int num_items) {
    double total = 0.0;

    for (int i = 0; i < num_items; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

// Function to print the list of items
void print_items(item_t* items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Laptop", 1000.00, 1);
    add_item(items, num_items, "Phone", 500.00, 2);
    add_item(items, num_items, "Tablet", 300.00, 3);

    printf("Items:\n");
    print_items(items, num_items);

    double total = calculate_total(items, num_items);
    printf("\nTotal cost: $%.2f\n", total);

    return 0;
}