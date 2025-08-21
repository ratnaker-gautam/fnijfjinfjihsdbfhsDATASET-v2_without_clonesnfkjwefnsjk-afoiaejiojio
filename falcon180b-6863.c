//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100
#define MAX_QTY_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    char quantity[MAX_QTY_LEN];
    char price[MAX_PRICE_LEN];
} item_t;

typedef struct {
    item_t items[MAX_ITEMS];
    int num_items;
} inventory_t;

void init_inventory(inventory_t* inv) {
    inv->num_items = 0;
}

void add_item(inventory_t* inv, item_t itm) {
    if (inv->num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    memcpy(&inv->items[inv->num_items], &itm, sizeof(item_t));
    inv->num_items++;
}

void display_inventory(inventory_t* inv) {
    printf("Item\tDescription\tQuantity\tPrice\n");
    for (int i = 0; i < inv->num_items; i++) {
        printf("%-10s", inv->items[i].name);
        printf("%-30s", inv->items[i].description);
        printf("%-10s", inv->items[i].quantity);
        printf("%-10s", inv->items[i].price);
        printf("\n");
    }
}

int main() {
    inventory_t inv;
    init_inventory(&inv);

    item_t itm1 = {"Water Bottle", "A bottle of clear water.", "10", "5"};
    item_t itm2 = {"Canned Food", "A can of preserved food.", "5", "10"};
    item_t itm3 = {"Medicine", "A small bottle of medicine.", "2", "20"};

    add_item(&inv, itm1);
    add_item(&inv, itm2);
    add_item(&inv, itm3);

    display_inventory(&inv);

    return 0;
}