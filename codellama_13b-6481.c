//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

void print_item(Item *item) {
    printf("Item: %s\n", item->name);
    printf("Quantity: %d\n", item->quantity);
}

void print_all_items(Item *items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        print_item(&items[i]);
    }
}

void update_item(Item *item, int quantity) {
    item->quantity += quantity;
}

void remove_item(Item *items, int *num_items, char *name) {
    for (int i = 0; i < *num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            for (int j = i; j < *num_items - 1; j++) {
                items[j] = items[j + 1];
            }
            (*num_items)--;
            return;
        }
    }
}

int main() {
    Item items[MAX_ITEMS];
    int num_items = 0;

    // Add items
    Item item1 = {"Apple", 5};
    Item item2 = {"Banana", 10};
    Item item3 = {"Orange", 20};
    items[num_items++] = item1;
    items[num_items++] = item2;
    items[num_items++] = item3;

    // Print all items
    print_all_items(items, num_items);

    // Update item
    update_item(&items[0], 10);
    print_item(&items[0]);

    // Remove item
    remove_item(items, &num_items, "Banana");
    print_all_items(items, num_items);

    return 0;
}