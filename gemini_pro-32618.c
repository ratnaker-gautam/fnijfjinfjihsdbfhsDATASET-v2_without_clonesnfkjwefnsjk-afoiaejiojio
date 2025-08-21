//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[100];
    int num_items;
} Store;

// Functions
void add_item(Store *store, Item item) {
    if (store->num_items < 100) {
        store->items[store->num_items] = item;
        store->num_items++;
    } else {
        printf("Error: Store is full.\n");
    }
}

void remove_item(Store *store, char *name) {
    int i;
    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            break;
        }
    }

    if (i < store->num_items) {
        for (int j = i; j < store->num_items - 1; j++) {
            store->items[j] = store->items[j + 1];
        }
        store->num_items--;
    } else {
        printf("Error: Item not found.\n");
    }
}

void print_store(Store store) {
    printf("Medical Store Management System\n");
    printf("-----------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < store.num_items; i++) {
        printf("%s\t%d\t%.2f\n", store.items[i].name, store.items[i].quantity, store.items[i].price);
    }
}

int main() {
    // Create a store
    Store store;
    store.num_items = 0;

    // Add some items to the store
    Item item1 = {"Cyberpunk 2077", 10, 59.99};
    add_item(&store, item1);
    Item item2 = {"The Witcher 3: Wild Hunt", 5, 39.99};
    add_item(&store, item2);
    Item item3 = {"Fallout 4", 7, 29.99};
    add_item(&store, item3);

    // Print the store
    print_store(store);

    // Remove an item from the store
    remove_item(&store, "The Witcher 3: Wild Hunt");

    // Print the store again
    print_store(store);

    return 0;
}