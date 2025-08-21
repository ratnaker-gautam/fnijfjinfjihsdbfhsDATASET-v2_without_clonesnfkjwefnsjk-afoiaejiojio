//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LEN 50
#define MAX_USERS 5

typedef struct {
    char name[ITEM_NAME_LEN];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
    pthread_mutex_t lock;
} Warehouse;

Warehouse warehouse;

void* addItem(void* arg) {
    char* itemName = (char*)arg;
    int quantity = rand() % 100 + 1; // Random quantity between 1-100

    pthread_mutex_lock(&warehouse.lock);
    if (warehouse.itemCount < MAX_ITEMS) {
        strcpy(warehouse.items[warehouse.itemCount].name, itemName);
        warehouse.items[warehouse.itemCount].quantity = quantity;
        warehouse.itemCount++;
        printf("Item added: %s, Quantity: %d\n", itemName, quantity);
    } else {
        printf("Warehouse is full! Cannot add item: %s\n", itemName);
    }
    pthread_mutex_unlock(&warehouse.lock);
    
    return NULL;
}

void* removeItem(void* arg) {
    char* itemName = (char*)arg;

    pthread_mutex_lock(&warehouse.lock);
    for (int i = 0; i < warehouse.itemCount; i++) {
        if (strcmp(warehouse.items[i].name, itemName) == 0) {
            printf("Removing item: %s, Quantity: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
            warehouse.items[i] = warehouse.items[warehouse.itemCount - 1]; // Replace with last item
            warehouse.itemCount--;
            break;
        }
    }
    pthread_mutex_unlock(&warehouse.lock);
    
    return NULL;
}

void* listItems(void* arg) {
    pthread_mutex_lock(&warehouse.lock);
    printf("Current items in the warehouse:\n");
    for (int i = 0; i < warehouse.itemCount; i++) {
        printf("- %s: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }
    pthread_mutex_unlock(&warehouse.lock);
    
    return NULL;
}

int main() {
    srand(time(NULL));
    warehouse.itemCount = 0;
    pthread_mutex_init(&warehouse.lock, NULL);
    
    pthread_t users[MAX_USERS];
    char* actions[] = {"Apples", "Bananas", "Oranges", "Grapes", "Pineapples"};

    for (int i = 0; i < MAX_USERS; i++) {
        int choice = rand() % 3; // Randomly choose an action: add, remove, or list
        if (choice == 0) {
            pthread_create(&users[i], NULL, addItem, actions[i]);
        } else if (choice == 1 && warehouse.itemCount > 0) {
            pthread_create(&users[i], NULL, removeItem, actions[i % warehouse.itemCount]);
        } else {
            pthread_create(&users[i], NULL, listItems, NULL);
        }
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(users[i], NULL);
    }

    pthread_mutex_destroy(&warehouse.lock);

    return 0;
}