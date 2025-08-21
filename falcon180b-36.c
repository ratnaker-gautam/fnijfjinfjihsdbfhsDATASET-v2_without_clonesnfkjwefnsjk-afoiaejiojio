//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000.00

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} item_t;

void add_item(item_t *items, int count, char *name, int quantity, double price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        exit(1);
    }
    strncpy(items[count].name, name, MAX_NAME_LEN);
    items[count].quantity = quantity;
    items[count].price = price;
    count++;
}

void remove_item(item_t *items, int count, int index) {
    if (index >= count) {
        printf("Error: Invalid item index.\n");
        exit(1);
    }
    count--;
    for (int i = index; i < count; i++) {
        items[i] = items[i + 1];
    }
}

void update_item(item_t *items, int count, int index, char *name, int quantity, double price) {
    if (index >= count) {
        printf("Error: Invalid item index.\n");
        exit(1);
    }
    strncpy(items[index].name, name, MAX_NAME_LEN);
    items[index].quantity = quantity;
    items[index].price = price;
}

void print_items(item_t *items, int count) {
    for (int i = 0; i < count; i++) {
        printf("Item %d:\n", i + 1);
        printf("Name: %s\n", items[i].name);
        printf("Quantity: %d\n", items[i].quantity);
        printf("Price: $%.2f\n\n", items[i].price);
    }
}

int main() {
    item_t items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Aspirin", 100, 0.50);
    add_item(items, count, "Band-Aids", 50, 0.25);
    add_item(items, count, "Gauze", 20, 1.00);

    print_items(items, count);

    remove_item(items, count, 1);

    print_items(items, count);

    update_item(items, count, 0, "Aspirin (New)", 200, 0.75);

    print_items(items, count);

    return 0;
}