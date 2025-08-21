//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 10000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Store;

void initialize_store(Store *store) {
    store->num_items = 0;
}

void add_item(Store *store, char *name, int quantity, float price) {
    if (store->num_items >= MAX_ITEMS) {
        printf("Error: Store is full.\n");
        return;
    }

    strcpy(store->items[store->num_items].name, name);
    store->items[store->num_items].quantity = quantity;
    store->items[store->num_items].price = price;

    store->num_items++;
}

void display_items(Store *store) {
    printf("Items in store:\n");

    for (int i = 0; i < store->num_items; i++) {
        printf("%s - Quantity: %d - Price: %.2f\n", store->items[i].name, store->items[i].quantity, store->items[i].price);
    }
}

void purchase_item(Store *store, char *name, int quantity) {
    for (int i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            if (store->items[i].quantity >= quantity) {
                store->items[i].quantity -= quantity;
                printf("Purchased %d units of %s.\n", quantity, name);
                return;
            } else {
                printf("Error: Not enough %s in stock.\n", name);
                return;
            }
        }
    }

    printf("Error: %s not found.\n", name);
}

int main() {
    Store store;
    initialize_store(&store);

    add_item(&store, "Band-Aid", 100, 0.50);
    add_item(&store, "Aspirin", 50, 1.00);
    add_item(&store, "Tylenol", 25, 2.50);

    display_items(&store);

    purchase_item(&store, "Band-Aid", 10);
    purchase_item(&store, "Aspirin", 20);

    display_items(&store);

    return 0;
}