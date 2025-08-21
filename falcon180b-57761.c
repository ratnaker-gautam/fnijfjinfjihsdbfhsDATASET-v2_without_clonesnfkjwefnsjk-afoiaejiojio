//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double cost;
} item_t;

void add_item(item_t* items, int* num_items, char* name, double cost) {
    if (*num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached\n");
        return;
    }
    strncpy(items[*num_items].name, name, MAX_NAME_LENGTH);
    items[*num_items].cost = cost;
    (*num_items)++;
}

void print_items(item_t* items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].cost);
    }
}

void calculate_total_cost(item_t* items, int num_items, double* total_cost) {
    *total_cost = 0.0;
    for (int i = 0; i < num_items; i++) {
        *total_cost += items[i].cost;
    }
}

int main() {
    int num_items = 0;
    item_t items[MAX_ITEMS];
    double total_cost = 0.0;

    add_item(items, &num_items, "Laptop", 1000.00);
    add_item(items, &num_items, "Phone", 500.00);
    add_item(items, &num_items, "Tablet", 300.00);

    printf("Items:\n");
    print_items(items, num_items);

    calculate_total_cost(items, num_items, &total_cost);
    printf("\nTotal cost: $%.2f\n", total_cost);

    return 0;
}