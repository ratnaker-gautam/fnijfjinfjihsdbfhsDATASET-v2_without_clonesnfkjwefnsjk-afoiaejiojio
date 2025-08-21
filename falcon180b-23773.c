//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double price;
    int quantity;
} Item;

void add_item(Item items[], int count, const char* name, double price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[count].name, name, sizeof(items[count].name));
    items[count].price = price;
    items[count].quantity = quantity;

    printf("Item added: %s - $%.2f - %d\n", items[count].name, items[count].price, items[count].quantity);
    count++;
}

void display_items(Item items[], int count) {
    printf("Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculate_total(Item items[], int count) {
    double total = 0.0;

    printf("Total cost: $%.2f\n", total);

    for (int i = 0; i < count; i++) {
        total += items[i].price * items[i].quantity;
    }

    printf("Total cost: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Laptop", 1000.00, 1);
    add_item(items, count, "Monitor", 200.00, 2);
    add_item(items, count, "Keyboard", 50.00, 1);

    display_items(items, count);
    calculate_total(items, count);

    return 0;
}