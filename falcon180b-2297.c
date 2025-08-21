//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME 50
#define MAX_QTY 1000

typedef struct {
    char item_name[MAX_ITEM_NAME];
    int qty;
    float price;
} Item;

void add_item(Item* items, int count, char* name, int qty, float price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[count].item_name, name);
    items[count].qty = qty;
    items[count].price = price;
    count++;
}

void display_items(Item* items, int count) {
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t%.2f\n", items[i].item_name, items[i].qty, items[i].price);
    }
}

void update_qty(Item* items, int count, char* name, int new_qty) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].item_name, name) == 0) {
            items[i].qty = new_qty;
            printf("Item quantity updated.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void remove_item(Item* items, int count, char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].item_name, name) == 0) {
            for (int j = i; j < count - 1; j++) {
                items[j] = items[j+1];
            }
            count--;
            printf("Item removed.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Apple", 100, 1.00);
    add_item(items, count, "Banana", 200, 0.50);
    add_item(items, count, "Orange", 300, 0.75);

    display_items(items, count);

    update_qty(items, count, "Apple", 50);
    display_items(items, count);

    remove_item(items, count, "Orange");
    display_items(items, count);

    return 0;
}