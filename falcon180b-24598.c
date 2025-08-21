//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_STORES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int num_items;
    Item items[MAX_ITEMS];
} Store;

void add_item(Store *store, char *name, int quantity, float price) {
    int i;
    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->items[i].quantity += quantity;
            return;
        }
    }
    if (store->num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(store->items[store->num_items].name, name);
    store->items[store->num_items].quantity = quantity;
    store->items[store->num_items].price = price;
    store->num_items++;
}

void remove_item(Store *store, char *name) {
    int i;
    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->items[i].quantity = 0;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void print_items(Store *store) {
    int i;
    for (i = 0; i < store->num_items; i++) {
        if (store->items[i].quantity > 0) {
            printf("%s: %d items at $%.2f each\n", store->items[i].name, store->items[i].quantity, store->items[i].price);
        }
    }
}

int main() {
    Store store1 = {"Store 1", 0};
    Store store2 = {"Store 2", 0};

    add_item(&store1, "Pencils", 100, 0.50);
    add_item(&store1, "Pens", 50, 1.00);
    add_item(&store2, "Paper", 200, 0.25);

    print_items(&store1);
    print_items(&store2);

    remove_item(&store1, "Pens");

    print_items(&store1);
    print_items(&store2);

    return 0;
}