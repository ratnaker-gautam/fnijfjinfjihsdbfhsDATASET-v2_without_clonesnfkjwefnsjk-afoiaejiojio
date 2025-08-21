//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 20
#define MAX_QTY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int qty;
    float price;
} item_t;

typedef struct {
    item_t items[MAX_ITEMS];
    int num_items;
} store_t;

void init_store(store_t *store) {
    store->num_items = 0;
}

void add_item(store_t *store, char *name, int qty, float price) {
    if (store->num_items >= MAX_ITEMS) {
        printf("Error: Store is full!\n");
        return;
    }

    strncpy(store->items[store->num_items].name, name, MAX_NAME_LEN);
    store->items[store->num_items].qty = qty;
    store->items[store->num_items].price = price;

    store->num_items++;
}

void print_items(store_t *store) {
    printf("Name\tQty\tPrice\n");
    for (int i = 0; i < store->num_items; i++) {
        printf("%s\t%d\t%.2f\n", store->items[i].name, store->items[i].qty, store->items[i].price);
    }
}

void main() {
    store_t store;
    init_store(&store);

    add_item(&store, "Aspirin", 100, 0.50);
    add_item(&store, "Ibuprofen", 50, 0.75);
    add_item(&store, "Paracetamol", 200, 0.25);

    print_items(&store);
}