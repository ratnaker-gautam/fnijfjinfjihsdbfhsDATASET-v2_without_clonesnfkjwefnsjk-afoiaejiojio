//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define PRODUCT_COUNT 10
#define CUSTOMER_COUNT 5

typedef struct {
    int id;
    int quantity;
    int price;
} product_t;

typedef struct {
    int id;
    int quantity;
} order_t;

typedef struct {
    sem_t mutex;
    sem_t full;
    sem_t empty;
    product_t buffer[PRODUCT_COUNT];
    int in;
    int out;
    int count;
} inventory_t;

typedef struct {
    sem_t mutex;
    order_t buffer[CUSTOMER_COUNT];
    int in;
    int out;
    int count;
} order_queue_t;

inventory_t inventory;
order_queue_t order_queue;

void *producer(void *arg) {
    while (true) {
        sem_wait(&inventory.empty);
        sem_wait(&inventory.mutex);

        product_t product = {
            .id = rand() % 100,
            .quantity = rand() % 10,
            .price = rand() % 100
        };
        inventory.buffer[inventory.in] = product;
        inventory.in = (inventory.in + 1) % PRODUCT_COUNT;
        inventory.count++;

        sem_post(&inventory.mutex);
        sem_post(&inventory.full);
    }
    return NULL;
}

void *consumer(void *arg) {
    while (true) {
        sem_wait(&inventory.full);
        sem_wait(&inventory.mutex);

        product_t product = inventory.buffer[inventory.out];
        inventory.out = (inventory.out + 1) % PRODUCT_COUNT;
        inventory.count--;

        sem_post(&inventory.mutex);
        sem_post(&inventory.empty);

        printf("Consumer %d: Product %d, Quantity %d, Price %d\n", *(int *)arg, product.id, product.quantity, product.price);
    }
    return NULL;
}

void *order_taker(void *arg) {
    while (true) {
        sem_wait(&order_queue.mutex);

        order_t order = {
            .id = rand() % 100,
            .quantity = rand() % 10
        };
        order_queue.buffer[order_queue.in] = order;
        order_queue.in = (order_queue.in + 1) % CUSTOMER_COUNT;
        order_queue.count++;

        sem_post(&order_queue.mutex);
    }
    return NULL;
}

void *order_processor(void *arg) {
    while (true) {
        sem_wait(&order_queue.mutex);

        order_t order = order_queue.buffer[order_queue.out];
        order_queue.out = (order_queue.out + 1) % CUSTOMER_COUNT;
        order_queue.count--;

        sem_post(&order_queue.mutex);

        printf("Order Processor: Order %d, Quantity %d\n", order.id, order.quantity);
    }
    return NULL;
}

int main() {
    sem_init(&inventory.mutex, 0, 1);
    sem_init(&inventory.full, 0, 0);
    sem_init(&inventory.empty, 0, PRODUCT_COUNT);
    inventory.in = 0;
    inventory.out = 0;
    inventory.count = 0;

    sem_init(&order_queue.mutex, 0, 1);
    order_queue.in = 0;
    order_queue.out = 0;
    order_queue.count = 0;

    pthread_t producer_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&producer_threads[i], NULL, producer, NULL);
    }

    pthread_t consumer_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&consumer_threads[i], NULL, consumer, &i);
    }

    pthread_t order_taker_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&order_taker_threads[i], NULL, order_taker, NULL);
    }

    pthread_t order_processor_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&order_processor_threads[i], NULL, order_processor, NULL);
    }

    while (true) {
        sleep(1);
    }

    return 0;
}