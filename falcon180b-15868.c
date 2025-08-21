//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LENGTH 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    double price;
} item_t;

item_t items[MAX_ITEMS];
int num_items;

void add_item(char* name, int quantity, double price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void remove_item(int index) {
    if (index >= num_items || index < 0) {
        printf("Error: Invalid item index\n");
        return;
    }
    num_items--;
    for (int i = index; i < num_items; i++) {
        memcpy(&items[i], &items[i+1], sizeof(item_t));
    }
}

void display_items() {
    printf("Item Name\t\tQuantity\t\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t\t%d\t\t$%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    num_items = 0;
    add_item("Apple", 10, 0.50);
    add_item("Banana", 5, 0.25);
    add_item("Orange", 15, 0.75);
    display_items();
    remove_item(1);
    display_items();
    return 0;
}