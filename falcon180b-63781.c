//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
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

void add_item(item_t *items, int num_items, char *name, char *amount) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    strncpy(items[num_items].amount, amount, MAX_AMOUNT_LEN);

    num_items++;
}

void print_items(item_t *items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %s\n", items[i].name, items[i].amount);
    }
}

void calculate_total(item_t *items, int num_items, char *currency) {
    double total = 0;

    printf("Total: %s %.2f\n", currency, total);
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Rent", "1000.00");
    add_item(items, num_items, "Utilities", "200.00");
    add_item(items, num_items, "Groceries", "500.00");

    print_items(items, num_items);

    calculate_total(items, num_items, "USD");

    return 0;
}