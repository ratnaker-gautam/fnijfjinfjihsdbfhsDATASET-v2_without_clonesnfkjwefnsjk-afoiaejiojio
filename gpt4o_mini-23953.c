//GPT-4o-mini DATASET v1.0 Category: Medical Store Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    pthread_mutex_t lock;
} Inventory;

Inventory inventory;

void initialize_inventory() {
    inventory.count = 0;
    pthread_mutex_init(&inventory.lock, NULL);
}

void add_item(const char *name, int quantity, float price) {
    pthread_mutex_lock(&inventory.lock);
    if (inventory.count < MAX_ITEMS) {
        strcpy(inventory.items[inventory.count].name, name);
        inventory.items[inventory.count].quantity = quantity;
        inventory.items[inventory.count].price = price;
        inventory.count++;
        printf("Added item: %s, Quantity: %d, Price: %.2f\n", name, quantity, price);
    } else {
        printf("Inventory full, cannot add item: %s\n", name);
    }
    pthread_mutex_unlock(&inventory.lock);
}

void remove_item(const char *name) {
    pthread_mutex_lock(&inventory.lock);
    for (int i = 0; i < inventory.count; i++) {
        if (strcmp(inventory.items[i].name, name) == 0) {
            printf("Removed item: %s\n", name);
            inventory.items[i] = inventory.items[inventory.count - 1]; // Move the last item into the current position
            inventory.count--;
            pthread_mutex_unlock(&inventory.lock);
            return;
        }
    }
    printf("Item not found: %s\n", name);
    pthread_mutex_unlock(&inventory.lock);
}

void *sell_item(void *arg) {
    char *item_name = (char *)arg;
    
    pthread_mutex_lock(&inventory.lock);
    for (int i = 0; i < inventory.count; i++) {
        if (strcmp(inventory.items[i].name, item_name) == 0) {
            if (inventory.items[i].quantity > 0) {
                inventory.items[i].quantity--;
                printf("Sold 1 unit of %s. Remaining: %d\n", item_name, inventory.items[i].quantity);
            } else {
                printf("Out of stock for item: %s\n", item_name);
            }
            pthread_mutex_unlock(&inventory.lock);
            return NULL;
        }
    }
    printf("Item not found for sale: %s\n", item_name);
    pthread_mutex_unlock(&inventory.lock);
    return NULL;
}

void *manage_inventory(void *arg) {
    char *operation = (char *)arg;
    if (strcmp(operation, "restock") == 0) {
        add_item("Aspirin", 20, 0.99);
        sleep(1); // Simulating delay
        add_item("Ibuprofen", 15, 1.49);
        sleep(1);
    }
    return NULL;
}

int main() {
    initialize_inventory();

    pthread_t manager_thread, sale_threads[5];

    pthread_create(&manager_thread, NULL, manage_inventory, "restock");

    sleep(2); // Wait for some items to be added

    // Simulate selling items
    char *items_to_sell[] = {"Aspirin", "Ibuprofen", "Aspirin", "Aspirin", "Ibuprofen"};
    for (int i = 0; i < 5; i++) {
        pthread_create(&sale_threads[i], NULL, sell_item, items_to_sell[i]);
        sleep(1); // Simulating delay between sales
    }

    // Wait for manager thread to finish
    pthread_join(manager_thread, NULL);
    
    // Wait for all sale threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(sale_threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&inventory.lock);
    printf("Inventory management completed.\n");

    return 0;
}