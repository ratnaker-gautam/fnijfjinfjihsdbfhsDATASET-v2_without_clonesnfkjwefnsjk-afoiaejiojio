//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float amount;
} item_t;

void add_item(item_t* items, int* num_items, char* name, float amount) {
    if (*num_items >= MAX_ITEMS) {
        printf("Error: Cannot add more items.\n");
        return;
    }

    strncpy(items[*num_items].name, name, MAX_NAME_LEN);
    items[*num_items].amount = amount;
    (*num_items)++;
}

void remove_item(item_t* items, int* num_items, int index) {
    if (index < 0 || index >= *num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    for (int i = index; i < *num_items - 1; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].amount = items[i+1].amount;
    }

    (*num_items)--;
}

void print_items(item_t* items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].amount);
    }
}

void main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, &num_items, "Rent", 1000);
    add_item(items, &num_items, "Utilities", 200);
    add_item(items, &num_items, "Groceries", 300);
    add_item(items, &num_items, "Entertainment", 100);

    print_items(items, num_items);

    remove_item(items, &num_items, 2);

    print_items(items, num_items);
}