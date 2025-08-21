//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double amount;
    int frequency;
} item;

void add_item(item* items, int num_items, char* name, double amount, int frequency) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].amount = amount;
    items[num_items].frequency = frequency;

    num_items++;
}

void print_items(item* items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - $%.2f (every %d months)\n", items[i].name, items[i].amount, items[i].frequency);
    }
}

void calculate_total_expenses(item* items, int num_items, int month) {
    double total_expenses = 0.0;

    for (int i = 0; i < num_items; i++) {
        if (month % items[i].frequency == 0) {
            total_expenses += items[i].amount;
        }
    }

    printf("Total expenses for this month: $%.2f\n", total_expenses);
}

int main() {
    item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Rent", 1000.00, 1);
    add_item(items, num_items, "Utilities", 200.00, 1);
    add_item(items, num_items, "Groceries", 300.00, 1);
    add_item(items, num_items, "Car Payment", 250.00, 1);

    int month = 1;

    while (month <= 12) {
        printf("Month %d:\n", month);
        print_items(items, num_items);
        calculate_total_expenses(items, num_items, month);

        month++;
    }

    return 0;
}