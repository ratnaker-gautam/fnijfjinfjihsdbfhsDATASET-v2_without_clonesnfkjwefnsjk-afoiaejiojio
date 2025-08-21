//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int item_count = 0;
pthread_mutex_t mutex;

void* add_item(void* arg) {
    Item newItem;
    strcpy(newItem.name, (char*)arg);
    newItem.quantity = rand() % 100 + 1;  // Random quantity between 1 and 100

    pthread_mutex_lock(&mutex);
    if (item_count < MAX_ITEMS) {
        warehouse[item_count++] = newItem;
        printf("Added item: %s, Quantity: %d\n", newItem.name, newItem.quantity);
    } else {
        printf("Warehouse full. Cannot add: %s\n", newItem.name);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* remove_item(void* arg) {
    char* item_name = (char*)arg;
    pthread_mutex_lock(&mutex);
    
    for (int i = 0; i < item_count; i++) {
        if (strcmp(warehouse[i].name, item_name) == 0) {
            printf("Removing item: %s, Quantity: %d\n", warehouse[i].name, warehouse[i].quantity);
            for (int j = i; j < item_count - 1; j++) {
                warehouse[j] = warehouse[j + 1];
            }
            item_count--;
            break;
        }
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* list_items(void* arg) {
    pthread_mutex_lock(&mutex);
    printf("-- Current Warehouse Inventory --\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item: %s, Quantity: %d\n", warehouse[i].name, warehouse[i].quantity);
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[10];
    pthread_mutex_init(&mutex, NULL);

    char* items_to_add[] = {"WidgetA", "GadgetB", "ApplianceC", "ToolD", "DeviceE"};
    char* items_to_remove[] = {"GadgetB", "WidgetA"};

    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, add_item, items_to_add[i]);
        sleep(1);  // Sleep to allow for asynchronous behavior
    }

    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i + 5], NULL, remove_item, items_to_remove[i]);
        sleep(1);  // Sleep to allow for asynchronous behavior
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 5; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_create(&threads[0], NULL, list_items, NULL);
    pthread_join(threads[0], NULL);

    pthread_mutex_destroy(&mutex);
    return 0;
}