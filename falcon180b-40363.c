//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

pthread_mutex_t item_mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *param) {
    int thread_id = *(int *) param;

    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&item_mutex);
        if (num_items < MAX_ITEMS) {
            items[num_items].id = i;
            sprintf(items[num_items].name, "Item %d", i);
            items[num_items].price = (float) i * 10;
            items[num_items].quantity = (int) (rand() % 50) + 1;
            num_items++;
        }
        pthread_mutex_unlock(&item_mutex);

        sleep(1);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished\n");

    for (int i = 0; i < num_items; i++) {
        printf("ID: %d, Name: %s, Price: %.2f, Quantity: %d\n", items[i].id, items[i].name, items[i].price, items[i].quantity);
    }

    return 0;
}