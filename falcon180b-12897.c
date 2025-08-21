//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYOR_BELTS 3
#define NUM_BAGGAGE_CARTS 5
#define NUM_WORKERS 10
#define BAG_SIZE 5

typedef struct {
    int belt_num;
    int cart_num;
    int worker_num;
} Bag;

Bag bags[NUM_BAGS];

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *worker_thread(void *arg) {
    int worker_num = *(int *) arg;
    int conveyor_belt;
    int baggage_cart;

    while (1) {
        pthread_mutex_lock(&mutex);
        conveyor_belt = bags[worker_num].belt_num;
        baggage_cart = bags[worker_num].cart_num;
        pthread_mutex_unlock(&mutex);

        printf("Worker %d is moving a bag from conveyor belt %d to baggage cart %d.\n", worker_num, conveyor_belt, baggage_cart);
        sleep(1);

        pthread_mutex_lock(&mutex);
        bags[worker_num].belt_num = -1;
        bags[worker_num].cart_num = -1;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void *baggage_cart_thread(void *arg) {
    int baggage_cart_num = *(int *) arg;

    while (1) {
        sleep(1);
    }

    return NULL;
}

int main() {
    int i, j, k;
    pthread_t threads[NUM_WORKERS];

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].belt_num = rand() % NUM_CONVEYOR_BELTS;
        bags[i].cart_num = -1;
        bags[i].worker_num = -1;
    }

    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&threads[i], NULL, worker_thread, &i);
    }

    for (i = 0; i < NUM_BAGGAGE_CARTS; i++) {
        pthread_create(&threads[NUM_WORKERS + i], NULL, baggage_cart_thread, &i);
    }

    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_BAGGAGE_CARTS; i++) {
        pthread_join(threads[NUM_WORKERS + i], NULL);
    }

    return 0;
}