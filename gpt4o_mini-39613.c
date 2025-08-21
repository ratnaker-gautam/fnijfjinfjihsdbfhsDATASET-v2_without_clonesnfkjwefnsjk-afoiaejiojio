//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    pthread_mutex_t mutex;
} Warehouse;

Warehouse warehouse;

void* addItem(void* arg) {
    char* item_name = (char*) arg;
    pthread_mutex_lock(&warehouse.mutex);

    if (warehouse.count < MAX_ITEMS) {
        strcpy(warehouse.items[warehouse.count].name, item_name);
        warehouse.items[warehouse.count].quantity = 1;
        warehouse.count++;
        printf("Added %s to the warehouse.\n", item_name);
    } else {
        printf("Warehouse is full! Cannot add %s.\n", item_name);
    }

    pthread_mutex_unlock(&warehouse.mutex);
    return NULL;
}

void* removeItem(void* arg) {
    char* item_name = (char*) arg;
    pthread_mutex_lock(&warehouse.mutex);

    for (int i = 0; i < warehouse.count; i++) {
        if (strcmp(warehouse.items[i].name, item_name) == 0) {
            warehouse.items[i].quantity--;
            if (warehouse.items[i].quantity <= 0) {
                printf("Removed %s from the warehouse.\n", item_name);
                for (int j = i; j < warehouse.count - 1; j++) {
                    warehouse.items[j] = warehouse.items[j + 1];
                }
                warehouse.count--;
            } else {
                printf("Decreased quantity of %s to %d.\n", item_name, warehouse.items[i].quantity);
            }
            pthread_mutex_unlock(&warehouse.mutex);
            return NULL;
        }
    }

    printf("%s not found in warehouse.\n", item_name);
    pthread_mutex_unlock(&warehouse.mutex);
    return NULL;
}

void* viewWarehouse(void* arg) {
    pthread_mutex_lock(&warehouse.mutex);

    printf("--- Warehouse Inventory ---\n");
    for (int i = 0; i < warehouse.count; i++) {
        printf("%s: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }
    printf("---------------------------\n");

    pthread_mutex_unlock(&warehouse.mutex);
    return NULL;
}

int main() {
    warehouse.count = 0;
    pthread_mutex_init(&warehouse.mutex, NULL);

    pthread_t threads[10];
    char* item1 = "Widget";
    char* item2 = "Gadget";
    char* item3 = "Thingamajig";

    pthread_create(&threads[0], NULL, addItem, item1);
    pthread_create(&threads[1], NULL, addItem, item2);
    pthread_create(&threads[2], NULL, addItem, item3);
    pthread_create(&threads[3], NULL, viewWarehouse, NULL);
    pthread_create(&threads[4], NULL, removeItem, item1);
    pthread_create(&threads[5], NULL, removeItem, item2);
    pthread_create(&threads[6], NULL, viewWarehouse, NULL);

    for (int i = 0; i < 7; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&warehouse.mutex);
    return 0;
}