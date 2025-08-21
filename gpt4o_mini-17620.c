//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    pthread_mutex_t lock;
} Warehouse;

Warehouse warehouse;

void* addItem(void* arg) {
    Item* newItem = (Item*)arg;

    pthread_mutex_lock(&warehouse.lock);
    if (warehouse.count < MAX_ITEMS) {
        warehouse.items[warehouse.count++] = *newItem;
        printf("Added item: %s, Quantity: %d\n", newItem->name, newItem->quantity);
    } else {
        printf("Warehouse is full! Can't add item: %s\n", newItem->name);
    }
    pthread_mutex_unlock(&warehouse.lock);
    return NULL;
}

void* removeItem(void* arg) {
    char* itemName = (char*)arg;

    pthread_mutex_lock(&warehouse.lock);
    for (int i = 0; i < warehouse.count; ++i) {
        if (strcmp(warehouse.items[i].name, itemName) == 0) {
            printf("Removed item: %s, Quantity: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
            // Shift items left
            for (int j = i; j < warehouse.count - 1; ++j) {
                warehouse.items[j] = warehouse.items[j + 1];
            }
            warehouse.count--;
            pthread_mutex_unlock(&warehouse.lock);
            return NULL;
        }
    }
    printf("Item %s not found for removal.\n", itemName);
    pthread_mutex_unlock(&warehouse.lock);
    return NULL;
}

void* listItems(void* arg) {
    pthread_mutex_lock(&warehouse.lock);
    printf("Current inventory:\n");
    for (int i = 0; i < warehouse.count; ++i) {
        printf("Item: %s, Quantity: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }
    pthread_mutex_unlock(&warehouse.lock);
    return NULL;
}

int main() {
    warehouse.count = 0;
    pthread_mutex_init(&warehouse.lock, NULL);

    pthread_t threads[10];
    Item itemsToAdd[] = {{"Widget", 10}, {"Gadget", 15}, {"Doodad", 5}, {"Thingamajig", 20}};

    for (int i = 0; i < 4; ++i) {
        pthread_create(&threads[i], NULL, addItem, (void*)&itemsToAdd[i]);
    }

    for (int i = 0; i < 4; ++i) {
        pthread_join(threads[i], NULL);
    }

    pthread_create(&threads[0], NULL, listItems, NULL);
    pthread_join(threads[0], NULL);

    char* itemsToRemove[] = {"Gadget", "Widget", "NonExistentItem"};
    for (int i = 0; i < 3; ++i) {
        pthread_create(&threads[i], NULL, removeItem, (void*)itemsToRemove[i]);
    }

    for (int i = 0; i < 3; ++i) {
        pthread_join(threads[i], NULL);
    }

    pthread_create(&threads[0], NULL, listItems, NULL);
    pthread_join(threads[0], NULL);

    pthread_mutex_destroy(&warehouse.lock);
    return 0;
}