//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_NUM_THREADS 10

typedef struct {
    int id;
    int quantity;
    int price;
} Product;

typedef struct {
    int index;
    int count;
} ThreadData;

Product warehouse[MAX_WAREHOUSE_SIZE];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i;

    for (i = data->index; i < MAX_WAREHOUSE_SIZE; i++) {
        pthread_mutex_lock(&mutex);
        if (warehouse[i].quantity > 0) {
            warehouse[i].quantity--;
            printf("Thread %d bought 1 unit of product %d\n", data->index, i);
        } else {
            printf("Thread %d could not buy product %d\n", data->index, i);
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_NUM_THREADS];

    for (i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        warehouse[i].id = i;
        warehouse[i].quantity = 10;
        warehouse[i].price = 100;
    }

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        ThreadData data;
        data.index = i;
        data.count = 0;
        pthread_create(&threads[i], NULL, thread_func, &data);
    }

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}