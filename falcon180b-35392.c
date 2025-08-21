//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    float price;
    int quantity;
};

void add_item(struct item* items, int count, char* name, float price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].price = price;
    items[count].quantity = quantity;
    count++;
}

void display_items(struct item* items, int count) {
    printf("Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculate_total(struct item* items, int count) {
    float total = 0.0;

    for (int i = 0; i < count; i++) {
        total += items[i].price * items[i].quantity;
    }

    printf("Total: $%.2f\n", total);
}

int main() {
    struct item items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Laptop", 1000.00, 1);
    add_item(items, count, "Phone", 500.00, 2);
    add_item(items, count, "Tablet", 300.00, 3);

    display_items(items, count);
    calculate_total(items, count);

    return 0;
}