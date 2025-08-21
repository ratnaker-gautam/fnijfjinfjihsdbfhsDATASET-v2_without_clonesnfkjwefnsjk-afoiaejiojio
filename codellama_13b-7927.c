//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: invasive
// medical_store_management_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ITEMS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
    int quantity;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Item items[MAX_ITEMS];
    int num_items;
} Store;

void add_item(Store* store, const char* name, int price, int quantity) {
    if (store->num_items >= MAX_ITEMS) {
        printf("Store is full, cannot add item.\n");
        return;
    }

    Item item = {name, price, quantity};
    store->items[store->num_items++] = item;
}

void print_items(const Store* store) {
    printf("Items in store:\n");
    for (int i = 0; i < store->num_items; i++) {
        printf("%s: $%d (%d in stock)\n", store->items[i].name, store->items[i].price, store->items[i].quantity);
    }
}

void remove_item(Store* store, const char* name) {
    for (int i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->items[i] = store->items[--store->num_items];
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    Store store = {"Medical Store", {NULL}, 0};

    add_item(&store, "Painkillers", 20, 100);
    add_item(&store, "Bandages", 10, 50);
    add_item(&store, "Antibiotics", 30, 20);
    add_item(&store, "Scalpels", 15, 30);

    print_items(&store);

    remove_item(&store, "Painkillers");

    print_items(&store);

    return 0;
}