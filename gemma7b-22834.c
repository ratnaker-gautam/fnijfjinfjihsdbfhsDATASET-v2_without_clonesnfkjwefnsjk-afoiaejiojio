//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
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
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void update_item(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void remove_item(char name[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void list_items() {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Item 1", 10, 10.0};
    add_item(item1);

    Item item2 = {"Item 2", 5, 20.0};
    add_item(item2);

    item1.quantity = 15;
    update_item(item1);

    remove_item("Item 2");

    list_items();

    return 0;
}