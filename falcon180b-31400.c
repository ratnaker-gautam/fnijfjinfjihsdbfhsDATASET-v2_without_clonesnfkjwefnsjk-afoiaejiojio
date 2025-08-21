//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
} item_t;

void add_item(item_t* items, int num_items, char* name, char* amount) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].amount, amount);
    num_items++;
}

void remove_item(item_t* items, int num_items, int index) {
    if (index >= num_items || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }
    for (int i = index; i < num_items - 1; i++) {
        strcpy(items[i].name, items[i+1].name);
        strcpy(items[i].amount, items[i+1].amount);
    }
    num_items--;
}

void print_items(item_t* items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%s: %s\n", items[i].name, items[i].amount);
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Salary", "1000");
    add_item(items, num_items, "Rent", "500");
    add_item(items, num_items, "Groceries", "200");
    add_item(items, num_items, "Utilities", "100");

    print_items(items, num_items);

    remove_item(items, num_items, 2);
    remove_item(items, num_items, 0);

    print_items(items, num_items);

    return 0;
}