//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_WORKERS 5
#define MAX_PIZZAS 10

pthread_mutex_t mutex;
pthread_cond_t cond;
int pizzas = 0;

void* worker_function(void* arg) {
    int worker_id = *((int*)arg);
    
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Check if there are pizzas to deliver
        while (pizzas == 0) {
            printf("Worker %d is waiting for pizzas to deliver...\n", worker_id);
            pthread_cond_wait(&cond, &mutex);
        }

        // Deliver a pizza
        pizzas--;
        printf("Worker %d delivered a pizza! Pizzas left: %d\n", worker_id, pizzas);

        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3 + 1);  // Simulate time taken to deliver a pizza
    }

    return NULL;
}

void* pizza_maker_function(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Make a pizza
        if (pizzas < MAX_PIZZAS) {
            pizzas++;
            printf("Pizza maker has made a pizza! Total pizzas: %d\n", pizzas);
            pthread_cond_broadcast(&cond);  // Notify waiting workers
        } else {
            printf("Pizza maker is waiting, kitchen is full with pizzas: %d\n", pizzas);
        }

        pthread_mutex_unlock(&mutex);
        sleep(rand() % 2 + 1);  // Simulate time taken to make a pizza
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t workers[NUM_WORKERS];
    pthread_t pizza_maker;

    // Initialize mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create worker threads
    int worker_ids[NUM_WORKERS];
    for (int i = 0; i < NUM_WORKERS; i++) {
        worker_ids[i] = i + 1;
        pthread_create(&workers[i], NULL, worker_function, &worker_ids[i]);
    }

    // Create a pizza maker thread
    pthread_create(&pizza_maker, NULL, pizza_maker_function, NULL);

    // Join threads (this part will not be reached because of infinite loops)
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }
    pthread_join(pizza_maker, NULL);

    // Clean up mutex and condition variable (not reached in this scenario)
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}