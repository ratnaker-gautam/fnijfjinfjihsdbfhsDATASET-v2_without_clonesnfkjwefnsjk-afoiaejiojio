//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
} item;

void add_item(item *items, int num_items, char *name, double amount) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    items[num_items].amount = amount;
    num_items++;
}

void remove_item(item *items, int num_items, int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }
    for (int i = index; i < num_items - 1; i++) {
        strcpy(items[i].name, items[i + 1].name);
        items[i].amount = items[i + 1].amount;
    }
    num_items--;
}

void print_items(item *items, int num_items) {
    printf("Item\tAmount\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\n", items[i].name, items[i].amount);
    }
}

int main() {
    item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Salary", 3000.00);
    add_item(items, num_items, "Rent", 1000.00);
    add_item(items, num_items, "Groceries", 200.00);

    print_items(items, num_items);

    remove_item(items, num_items, 1);

    print_items(items, num_items);

    return 0;
}