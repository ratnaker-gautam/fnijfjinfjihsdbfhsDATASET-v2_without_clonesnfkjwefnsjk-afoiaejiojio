//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void add_item(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Warehouse is full.\n");
}

void update_item(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void list_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    Item item1 = {"Item 1", 10, 20.0};
    Item item2 = {"Item 2", 20, 30.0};
    Item item3 = {"Item 3", 30, 40.0};

    add_item(item1);
    add_item(item2);
    add_item(item3);

    list_items();

    item2.quantity = 15;
    update_item(item2);

    list_items();

    return 0;
}