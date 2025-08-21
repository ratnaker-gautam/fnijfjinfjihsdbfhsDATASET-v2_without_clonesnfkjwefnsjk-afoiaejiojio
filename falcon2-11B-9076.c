//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_QUANTITY 10
#define MAX_PRICE 999.99

typedef struct {
    char name[50];
    int quantity;
    double price;
} item;

typedef struct {
    char name[50];
    item items[MAX_ITEMS];
    int num_items;
    double total_price;
} store;

void init_store(store* store_ptr) {
    memset(store_ptr->items, 0, sizeof(store_ptr->items));
    store_ptr->num_items = 0;
    store_ptr->total_price = 0.0;
}

void add_item(store* store_ptr, const char* item_name, int quantity, double price) {
    if (store_ptr->num_items == MAX_ITEMS) {
        printf("Error: Store is full\n");
        return;
    }

    if (quantity < 0 || price < 0) {
        printf("Error: Invalid quantity or price\n");
        return;
    }

    if (store_ptr->total_price + price * quantity > MAX_PRICE) {
        printf("Error: Maximum price exceeded\n");
        return;
    }

    strncpy(store_ptr->items[store_ptr->num_items].name, item_name, sizeof(store_ptr->items[store_ptr->num_items].name));
    store_ptr->items[store_ptr->num_items].quantity = quantity;
    store_ptr->items[store_ptr->num_items].price = price;
    store_ptr->num_items++;
    store_ptr->total_price += price * quantity;
}

void remove_item(store* store_ptr, int index) {
    if (index < 0 || index >= store_ptr->num_items) {
        printf("Error: Invalid index\n");
        return;
    }

    for (int i = index; i < store_ptr->num_items - 1; i++) {
        store_ptr->items[i] = store_ptr->items[i + 1];
    }

    store_ptr->num_items--;
    store_ptr->total_price -= store_ptr->items[index].price * store_ptr->items[index].quantity;
}

void display_items(store* store_ptr) {
    printf("Items:\n");
    for (int i = 0; i < store_ptr->num_items; i++) {
        printf("Name: %s, Quantity: %d, Price: $%.2f\n", store_ptr->items[i].name, store_ptr->items[i].quantity, store_ptr->items[i].price);
    }
}

void display_total(store* store_ptr) {
    printf("Total Price: $%.2f\n", store_ptr->total_price);
}

int main() {
    srand(time(NULL));
    store store1;

    init_store(&store1);

    add_item(&store1, "Aspirin", 100, 0.99);
    add_item(&store1, "Paracetamol", 200, 1.99);
    add_item(&store1, "Tylenol", 150, 2.99);
    add_item(&store1, "Panadol", 50, 3.99);

    display_items(&store1);
    display_total(&store1);

    remove_item(&store1, 2);
    remove_item(&store1, 3);

    display_items(&store1);
    display_total(&store1);

    return 0;
}