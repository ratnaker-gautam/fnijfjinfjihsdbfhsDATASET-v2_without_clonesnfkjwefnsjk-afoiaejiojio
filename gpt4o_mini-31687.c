//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int item_count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* add_item(void* arg) {
    Item* new_item = (Item*)arg;

    pthread_mutex_lock(&mutex);
    if (item_count < MAX_ITEMS) {
        warehouse[item_count++] = *new_item;
        printf("Added item: %s, Quantity: %d\n", new_item->name, new_item->quantity);
    } else {
        printf("Warehouse full. Cannot add item: %s\n", new_item->name);
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* remove_item(void* arg) {
    char* item_name = (char*)arg;

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < item_count; i++) {
        if (strcmp(warehouse[i].name, item_name) == 0) {
            printf("Removed item: %s, Quantity: %d\n", warehouse[i].name, warehouse[i].quantity);
            warehouse[i] = warehouse[--item_count]; // Remove item by replacing it with the last item
            return NULL;
        }
    }
    printf("Item not found: %s\n", item_name);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* list_items(void* arg) {
    pthread_mutex_lock(&mutex);
    printf("Current Inventory:\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item: %s, Quantity: %d\n", warehouse[i].name, warehouse[i].quantity);
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* simulate_warehouse(void* arg) {
    pthread_t threads[5];
    Item items[] = {{"Apples", 100}, {"Bananas", 150}, {"Cherries", 75}, {"Dates", 50}, {"Elderberries", 25}};
    char* items_to_remove[] = {"Bananas", "Cherries", "Elderberries"};

    // Adding items to the warehouse
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, add_item, (void*)&items[i]);
        usleep(50000); // Sleep to make it asynchronous
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    // Listing items
    pthread_create(&threads[0], NULL, list_items, NULL);
    pthread_join(threads[0], NULL);

    // Removing items from the warehouse
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i % 3], NULL, remove_item, (void*)items_to_remove[i]);
        usleep(100000); // Sleep to make it asynchronous
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i % 3], NULL);
    }

    // Listing items again
    pthread_create(&threads[0], NULL, list_items, NULL);
    pthread_join(threads[0], NULL);

    return NULL;
}

int main() {
    pthread_t sim_thread;
    pthread_create(&sim_thread, NULL, simulate_warehouse, NULL);
    pthread_join(sim_thread, NULL);
    
    pthread_mutex_destroy(&mutex);
    return 0;
}