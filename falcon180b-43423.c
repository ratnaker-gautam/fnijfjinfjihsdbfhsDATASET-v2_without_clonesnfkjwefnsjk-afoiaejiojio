//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} item_t;

void add_item(item_t *items, int num_items, char *name, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    items[num_items].price = price;
    num_items++;
}

void remove_item(item_t *items, int num_items, int index) {
    if (index >= num_items) {
        printf("Error: Invalid index\n");
        return;
    }

    num_items--;
    for (int i = index; i < num_items; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].price = items[i+1].price;
    }
}

void print_items(item_t *items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - $%.2f\n", items[i].name, items[i].price);
    }
}

void calculate_total(item_t *items, int num_items) {
    float total = 0;
    for (int i = 0; i < num_items; i++) {
        total += items[i].price;
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Laptop", 1000);
    add_item(items, num_items, "Phone", 500);
    add_item(items, num_items, "Tablet", 300);

    print_items(items, num_items);

    remove_item(items, num_items, 1);

    print_items(items, num_items);

    calculate_total(items, num_items);

    return 0;
}