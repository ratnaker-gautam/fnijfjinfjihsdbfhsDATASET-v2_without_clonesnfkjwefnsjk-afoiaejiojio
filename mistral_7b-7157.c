//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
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

int add_item(Store *store, const char *name, int quantity, float price) {
    if (store->num_items >= MAX_ITEMS) {
        return 0;
    }

    strcpy(store->items[store->num_items].name, name);
    store->items[store->num_items].quantity = quantity;
    store->items[store->num_items].price = price;

    store->num_items++;

    return 1;
}

int remove_item(Store *store, const char *name) {
    int i;

    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            for (; i < store->num_items - 1; i++) {
                store->items[i] = store->items[i + 1];
            }

            store->num_items--;

            return 1;
        }
    }

    return 0;
}

void print_inventory(const Store *store) {
    int i;

    printf("\nCURRENT INVENTORY\n");

    for (i = 0; i < store->num_items; i++) {
        printf("%s: %d units, price: %.2f gold pieces\n", store->items[i].name, store->items[i].quantity, store->items[i].price);
    }
}

int main() {
    Store my_store;
    initialize_store(&my_store);

    add_item(&my_store, "Potion of Healing", 10, 2.5);
    add_item(&my_store, "Elixir of Strength", 5, 5.0);
    add_item(&my_store, "Balm of Peace", 15, 1.5);

    print_inventory(&my_store);

    remove_item(&my_store, "Elixir of Strength");

    print_inventory(&my_store);

    return 0;
}