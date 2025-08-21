//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ITEMS 10
#define NUM_THREADS 3

int item_ids[NUM_ITEMS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int item_quantities[NUM_ITEMS] = {10, 5, 20, 15, 30, 25, 40, 35, 50, 45};

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* receive_order(void* id) {
    int thread_id = *((int*)id);
    printf("Thread %d received order %d\n", thread_id, rand() % NUM_ITEMS);
    pthread_mutex_lock(&mutex);
    if (item_quantities[thread_id] > 0) {
        item_quantities[thread_id]--;
        pthread_mutex_unlock(&mutex);
    } else {
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* fulfill_order(void* id) {
    int thread_id = *((int*)id);
    int order_id = rand() % NUM_ITEMS;
    printf("Thread %d fulfilling order %d\n", thread_id, order_id);
    pthread_mutex_lock(&mutex);
    item_quantities[thread_id]++;
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, receive_order, (void*)&thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, fulfill_order, (void*)&thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("Item %d: %d\n", i, item_quantities[i]);
    }

    return 0;
}