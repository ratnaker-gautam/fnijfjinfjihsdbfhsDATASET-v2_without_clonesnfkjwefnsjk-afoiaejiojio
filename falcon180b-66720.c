//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    int value;
} item_t;

void init_item(item_t* item) {
    strcpy(item->name, "");
    item->quantity = 0;
    item->value = 0;
}

void print_item(item_t* item) {
    printf("Name: %s\n", item->name);
    printf("Quantity: %d\n", item->quantity);
    printf("Value: %d\n", item->value);
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    init_item(&items[num_items]);
    strcpy(items[num_items].name, "Water");
    items[num_items].quantity = 10;
    items[num_items].value = 5;
    num_items++;

    init_item(&items[num_items]);
    strcpy(items[num_items].name, "Food");
    items[num_items].quantity = 5;
    items[num_items].value = 10;
    num_items++;

    init_item(&items[num_items]);
    strcpy(items[num_items].name, "Medicine");
    items[num_items].quantity = 2;
    items[num_items].value = 20;
    num_items++;

    printf("Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        print_item(&items[i]);
    }

    return 0;
}