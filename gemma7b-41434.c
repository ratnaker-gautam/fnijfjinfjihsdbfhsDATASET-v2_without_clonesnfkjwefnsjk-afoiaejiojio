//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct item {
    char name[20];
    int quantity;
    double price;
} item_t;

item_t items[MAX_ITEMS];

void update_inventory(item_t item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i].quantity++;
            break;
        }
    }
    if (i == MAX_ITEMS) {
        items[MAX_ITEMS - 1] = item;
    }
}

int main() {
    item_t banana = {"Banana", 10, 1.20};
    item_t apple = {"Apple", 5, 1.50};
    item_t orange = {"Orange", 7, 1.70};

    update_inventory(banana);
    update_inventory(apple);
    update_inventory(orange);

    int total_items = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name) {
            total_items++;
        }
    }

    printf("Total items in inventory: %d\n", total_items);
    printf("List of items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name) {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    return 0;
}