//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <semaphore.h>

#define NUM_BARISTAS 3
#define NUM_CUSTOMERS 10
#define MAX_ORDERS 5

typedef struct {
    int id;
    char order[50];
} Order;

typedef struct {
    Order orders[MAX_ORDERS];
    int count;
    sem_t sem;
    pthread_mutex_t mutex;
} CoffeeShop;

CoffeeShop coffeeShop;

void* barista(void* arg) {
    int id = *(int*)arg;
    while (1) {
        sem_wait(&coffeeShop.sem);

        pthread_mutex_lock(&coffeeShop.mutex);
        if (coffeeShop.count > 0) {
            Order currentOrder = coffeeShop.orders[--coffeeShop.count];
            printf("Barista %d is preparing: %s\n", id, currentOrder.order);
            pthread_mutex_unlock(&coffeeShop.mutex);
            sleep(rand() % 3 + 1); // Simulates time to prepare order
            printf("Barista %d finished: %s\n", id, currentOrder.order);
        } else {
            pthread_mutex_unlock(&coffeeShop.mutex);
            break;
        }
    }
    return NULL;
}

void* customer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < rand() % 3 + 1; i++) {
        char order[50];
        sprintf(order, "Coffee #%d from Customer %d", rand() % 100, id);

        pthread_mutex_lock(&coffeeShop.mutex);
        if (coffeeShop.count < MAX_ORDERS) {
            coffeeShop.orders[coffeeShop.count++] = (Order){id, ""};
            strcpy(coffeeShop.orders[coffeeShop.count - 1].order, order);
            printf("Customer %d placed an order: %s\n", id, order);
            sem_post(&coffeeShop.sem);
        } else {
            printf("Customer %d could not place order, shop is full.\n", id);
        }
        pthread_mutex_unlock(&coffeeShop.mutex);
        sleep(rand() % 5); // Simulate time between customers' orders
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    coffeeShop.count = 0;
    sem_init(&coffeeShop.sem, 0, 0);
    pthread_mutex_init(&coffeeShop.mutex, NULL);

    pthread_t baristas[NUM_BARISTAS];
    pthread_t customers[NUM_CUSTOMERS];
    int baristaIds[NUM_BARISTAS];
    int customerIds[NUM_CUSTOMERS];

    for (int i = 0; i < NUM_BARISTAS; i++) {
        baristaIds[i] = i + 1;
        pthread_create(&baristas[i], NULL, barista, &baristaIds[i]);
    }

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        customerIds[i] = i + 1;
        pthread_create(&customers[i], NULL, customer, &customerIds[i]);
    }

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customers[i], NULL);
    }

    // Let the baristas finish
    for (int i = 0; i < NUM_BARISTAS; i++) {
        sem_post(&coffeeShop.sem);  // Signal baristas to finish any remaining orders
    }
    
    for (int i = 0; i < NUM_BARISTAS; i++) {
        pthread_join(baristas[i], NULL);
    }

    printf("All orders are served, time for a coffee break!\n");

    sem_destroy(&coffeeShop.sem);
    pthread_mutex_destroy(&coffeeShop.mutex);
    return 0;
}