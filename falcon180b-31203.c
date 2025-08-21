//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 1000
#define NUM_THREADS 3

int shared_data[MAX];
pthread_mutex_t mutex;

void *producer(void *arg) {
    int i = *(int *) arg;
    int count = 0;

    while (count < 10) {
        pthread_mutex_lock(&mutex);
        int j;
        for (j = 0; j < MAX; j++) {
            if (shared_data[j] == -1) {
                shared_data[j] = i;
                printf("Producer %d produced %d\n", i, j);
                count++;
                break;
            }
        }
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }

    return NULL;
}

void *consumer(void *arg) {
    int i = *(int *) arg;
    int count = 0;

    while (count < 10) {
        pthread_mutex_lock(&mutex);
        int j;
        for (j = 0; j < MAX; j++) {
            if (shared_data[j]!= -1 && shared_data[j] % 2 == 0) {
                shared_data[j] = -1;
                printf("Consumer %d consumed %d\n", i, j);
                count++;
                break;
            }
        }
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, producer, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}