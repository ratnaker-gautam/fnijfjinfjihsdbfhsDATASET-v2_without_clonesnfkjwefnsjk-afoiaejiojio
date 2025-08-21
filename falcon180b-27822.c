//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
} item;

void add_item(item* items, int* num_items, char* name, char* amount) {
    if (*num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[*num_items].name, name);
    strcpy(items[*num_items].amount, amount);

    (*num_items)++;
}

void remove_item(item* items, int* num_items, int index) {
    if (index >= *num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    (*num_items)--;
    memmove(&items[index], &items[index + 1], sizeof(item) * (*num_items - index));
}

void print_items(item* items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %s\n", items[i].name, items[i].amount);
    }
}

int main() {
    item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, &num_items, "Rent", "1000.00");
    add_item(items, &num_items, "Utilities", "200.00");
    add_item(items, &num_items, "Groceries", "500.00");

    print_items(items, num_items);

    remove_item(items, &num_items, 1);

    print_items(items, num_items);

    return 0;
}