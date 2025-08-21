//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    int price;
    int quantity;
};

struct store {
    int num_items;
    struct item items[MAX_ITEMS];
};

struct store create_store() {
    struct store s;
    s.num_items = 0;
    return s;
}

void add_item(struct store* store, char* name, int price, int quantity) {
    if (store->num_items >= MAX_ITEMS) {
        printf("Store is full.\n");
        return;
    }
    if (strlen(name) > 50) {
        printf("Item name is too long.\n");
        return;
    }
    if (price < 0 || quantity < 0) {
        printf("Invalid price or quantity.\n");
        return;
    }
    struct item item;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    store->items[store->num_items] = item;
    store->num_items++;
}

void remove_item(struct store* store, char* name) {
    int i;
    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            strcpy(store->items[i].name, "");
            store->items[i].price = 0;
            store->items[i].quantity = 0;
            store->num_items--;
            break;
        }
    }
}

void print_items(struct store* store) {
    int i;
    printf("Store items:\n");
    for (i = 0; i < store->num_items; i++) {
        printf("Item: %s\n", store->items[i].name);
        printf("Price: %d\n", store->items[i].price);
        printf("Quantity: %d\n", store->items[i].quantity);
    }
}

int main() {
    struct store store;
    store = create_store();
    add_item(&store, "Asprin", 10, 100);
    add_item(&store, "Band-Aids", 5, 50);
    add_item(&store, "Gauze", 1, 10);
    print_items(&store);
    remove_item(&store, "Asprin");
    print_items(&store);
    return 0;
}