//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_STOCKS 5
#define NUM_THREADS 4

struct stock {
    char *name;
    double price;
};

struct stock stocks[NUM_STOCKS] = {
    {"AAPL", 120.0},
    {"GOOG", 800.0},
    {"MSFT", 150.0},
    {"AMZN", 1800.0},
    {"TSLA", 800.0}
};

pthread_mutex_t mutex;

void *thread_func(void *arg) {
    int i;
    while (1) {
        pthread_mutex_lock(&mutex);
        for (i = 0; i < NUM_STOCKS; i++) {
            stocks[i].price += (rand() % 10) - 5;
        }
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);

    return 0;
}