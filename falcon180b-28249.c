//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double cost;
    double quantity;
} item_t;

void add_item(item_t* items, int num_items, char* name, double cost, double quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].cost = cost;
    items[num_items].quantity = quantity;
    num_items++;
}

void print_items(item_t* items, int num_items) {
    printf("Name\tCost\tQuantity\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\t%.2f\n", items[i].name, items[i].cost, items[i].quantity);
    }
}

void calculate_total_cost(item_t* items, int num_items, double* total_cost) {
    *total_cost = 0;
    for (int i = 0; i < num_items; i++) {
        *total_cost += items[i].cost * items[i].quantity;
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;
    double total_cost = 0;

    add_item(items, num_items, "Rent", 1000, 1);
    add_item(items, num_items, "Utilities", 150, 1);
    add_item(items, num_items, "Groceries", 200, 2);
    add_item(items, num_items, "Entertainment", 50, 2);
    add_item(items, num_items, "Savings", -500, 1);

    print_items(items, num_items);

    calculate_total_cost(items, num_items, &total_cost);
    printf("Total Cost: $%.2f\n", total_cost);

    return 0;
}