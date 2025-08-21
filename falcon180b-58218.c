//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

struct item {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
};

void add_item(struct item *items, int num_items, char *name, double price, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    items[num_items].price = price;
    items[num_items].quantity = quantity;

    num_items++;
}

void print_items(struct item *items, int num_items) {
    printf("Name\tPrice\tQuantity\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\t%d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculate_total(struct item *items, int num_items) {
    double total = 0.0;

    for (int i = 0; i < num_items; i++) {
        total += items[i].price * items[i].quantity;
    }

    printf("Total: $%.2f\n", total);
}

int main() {
    struct item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Apple", 0.50, 5);
    add_item(items, num_items, "Banana", 0.25, 10);
    add_item(items, num_items, "Orange", 0.75, 3);

    print_items(items, num_items);
    calculate_total(items, num_items);

    return 0;
}