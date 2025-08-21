//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    int stock;
    float price;
} Item;

typedef struct {
    Item items[100];
    int count;
} Store;

void addItem(Store *store, const char *name, int stock, float price) {
    if (store->count >= 100) {
        printf("Store is full.\n");
        return;
    }
    strcpy(store->items[store->count].name, name);
    store->items[store->count].stock = stock;
    store->items[store->count].price = price;
    store->count++;
}

void displayStore(const Store *store) {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < store->count; i++) {
        printf("%s: %d units @ %.2f\n", store->items[i].name, store->items[i].stock, store->items[i].price);
    }
}

void sellItem(Store *store, const char *name, int quantity) {
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            if (store->items[i].stock >= quantity) {
                store->items[i].stock -= quantity;
                printf("%d units of %s sold.\n", quantity, name);
                return;
            } else {
                printf("Insufficient stock for %s.\n", name);
                return;
            }
        }
    }
    printf("Item not found in inventory.\n");
}

int main() {
    Store myStore;

    addItem(&myStore, "Aspirin", 50, 1.5);
    addItem(&myStore, "Paracetamol", 75, 2.0);
    addItem(&myStore, "Ibuprofen", 25, 2.5);

    displayStore(&myStore);

    sellItem(&myStore, "Aspirin", 10);
    sellItem(&myStore, "Paracetamol", 15);
    sellItem(&myStore, "Ibuprofen", 5);

    displayStore(&myStore);

    return 0;
}