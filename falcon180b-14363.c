//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_ITEMS 1000

typedef struct item {
    int id;
    char name[50];
    int quantity;
} Item;

Item items[MAX_ITEMS];

void *add_item(void *arg) {
    int id = *(int *) arg;
    printf("Adding item %d\n", id);
    items[id].id = id;
    strcpy(items[id].name, "Item ");
    items[id].quantity = 0;
    return NULL;
}

void *update_item(void *arg) {
    int id = *(int *) arg;
    printf("Updating item %d\n", id);
    items[id].quantity += 10;
    return NULL;
}

void *delete_item(void *arg) {
    int id = *(int *) arg;
    printf("Deleting item %d\n", id);
    items[id].id = -1;
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        int id = rand() % MAX_ITEMS;
        int choice = rand() % 3;

        switch (choice) {
            case 0:
                pthread_create(&threads[i], NULL, add_item, &id);
                break;
            case 1:
                pthread_create(&threads[i], NULL, update_item, &id);
                break;
            case 2:
                pthread_create(&threads[i], NULL, delete_item, &id);
                break;
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}