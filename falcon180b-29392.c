//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEMS_PER_WAREHOUSE 1000

typedef struct {
    int item_id;
    char item_name[50];
    int quantity;
    int price;
} Item;

typedef struct {
    int warehouse_id;
    char warehouse_name[50];
    Item items[MAX_ITEMS_PER_WAREHOUSE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->warehouse_id = 0;
    w->num_items = 0;
}

void add_item(Warehouse* w, Item i) {
    if (w->num_items >= MAX_ITEMS_PER_WAREHOUSE) {
        printf("Warehouse is full.\n");
        return;
    }
    w->items[w->num_items] = i;
    w->num_items++;
}

void remove_item(Warehouse* w, int item_id) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (w->items[i].item_id == item_id) {
            w->num_items--;
            return;
        }
    }
    printf("Item not found.\n");
}

void print_warehouse(Warehouse* w) {
    int i;
    printf("Warehouse ID: %d\n", w->warehouse_id);
    printf("Warehouse Name: %s\n", w->warehouse_name);
    printf("Number of Items: %d\n", w->num_items);
    for (i = 0; i < w->num_items; i++) {
        printf("Item ID: %d\n", w->items[i].item_id);
        printf("Item Name: %s\n", w->items[i].item_name);
        printf("Quantity: %d\n", w->items[i].quantity);
        printf("Price: $%d\n", w->items[i].price);
        printf("\n");
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);
    add_item(&w, (Item) {.item_id = 1,.item_name = "Apple",.quantity = 100,.price = 50 });
    add_item(&w, (Item) {.item_id = 2,.item_name = "Banana",.quantity = 200,.price = 25 });
    print_warehouse(&w);
    remove_item(&w, 1);
    print_warehouse(&w);
    return 0;
}