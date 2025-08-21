//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_ITEMS 100
#define MAX_PLAYERS 5

sem_t warehouse_lock;

typedef struct {
    char item_name[50];
    int quantity;
} WarehouseItem;

WarehouseItem warehouse[MAX_ITEMS];
int item_count = 0;

void* player_operations(void* player_id) {
    int id = *((int *)player_id);
    free(player_id);
    
    for (int i = 0; i < 5; i++) {
        sem_wait(&warehouse_lock); // wait for lock
        
        int op = rand() % 2; // 0 for add, 1 for remove
        int index = rand() % item_count; // select a random item index
        
        if (op == 0) {
            // Add items
            int quantity_to_add = rand() % 20 + 1; // Add between 1 to 20 items
            warehouse[index].quantity += quantity_to_add;
            printf("Player %d added %d units of %s. New quantity: %d\n", id, quantity_to_add, warehouse[index].item_name, warehouse[index].quantity);
        } else {
            // Remove items
            int quantity_to_remove = rand() % (warehouse[index].quantity + 1); // Remove up to the available quantity
            warehouse[index].quantity -= quantity_to_remove;
            printf("Player %d removed %d units of %s. New quantity: %d\n", id, quantity_to_remove, warehouse[index].item_name, warehouse[index].quantity);
        }
        
        sem_post(&warehouse_lock); // release lock
        
        // Sleep for a random period to simulate time taken for operations
        sleep(rand() % 3);
    }

    return NULL;
}

void initialize_warehouse() {
    strcpy(warehouse[item_count].item_name, "Apples");
    warehouse[item_count].quantity = 10;
    item_count++;

    strcpy(warehouse[item_count].item_name, "Oranges");
    warehouse[item_count].quantity = 20;
    item_count++;

    strcpy(warehouse[item_count].item_name, "Bananas");
    warehouse[item_count].quantity = 30;
    item_count++;

    strcpy(warehouse[item_count].item_name, "Grapes");
    warehouse[item_count].quantity = 15;
    item_count++;

    strcpy(warehouse[item_count].item_name, "Mangoes");
    warehouse[item_count].quantity = 25;
    item_count++;
}

int main() {
    pthread_t players[MAX_PLAYERS];

    sem_init(&warehouse_lock, 0, 1); // Initialize semaphore for managing warehouse access
    initialize_warehouse(); // Pre-fill the warehouse with items

    for (int i = 0; i < MAX_PLAYERS; i++) {
        int* player_id = malloc(sizeof(int));
        *player_id = i + 1; // Assign player id starting from 1
        pthread_create(&players[i], NULL, player_operations, player_id); // Create player threads
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL); // Wait for all players to finish
    }

    sem_destroy(&warehouse_lock); // Cleanup semaphore
    return 0;
}