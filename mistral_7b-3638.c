//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH_MEDICINE 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Item items[MAX_ITEMS];
} Store;

void initializeStore(Store *store) {
    strcpy(store->name, "Capulet Pharmacy");
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(store->items[i].name, "");
        store->items[i].stock = 0;
    }
}

void addItem(Store *store, char *itemName, int stock) {
    int index = -1;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strlen(store->items[i].name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("No space left for '%s' in the store.\n", itemName);
        return;
    }

    strcpy(store->items[index].name, itemName);
    store->items[index].stock = stock;
}

void printStore(Store store) {
    printf("\n%s Inventory:\n", store.name);
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strlen(store.items[i].name) > 0) {
            printf("%s: %d\n", store.items[i].name, store.items[i].stock);
        }
    }
}

int main() {
    Store capulets;
    initializeStore(&capulets);

    addItem(&capulets, "Aspirin", 100);
    addItem(&capulets, "Paracetamol", 50);
    addItem(&capulets, "Bandages", 20);
    addItem(&capulets, "Alcohol Swabs", 50);

    printStore(capulets);

    return 0;
}