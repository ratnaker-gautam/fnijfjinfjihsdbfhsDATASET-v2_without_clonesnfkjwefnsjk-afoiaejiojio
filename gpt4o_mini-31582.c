//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

pthread_mutex_t lock;
pthread_cond_t cond_full, cond_empty;

int buffer[BUFFER_SIZE];
int count = 0;

void *producer(void *param) {
    int produced = 0;
    while (produced < 50) {
        pthread_mutex_lock(&lock);
        while (count == BUFFER_SIZE) {
            pthread_cond_wait(&cond_full, &lock);
        }

        // Produce an item
        buffer[count] = produced;
        printf("Producer produced: %d\n", produced);
        count++;
        produced++;

        pthread_cond_signal(&cond_empty);
        pthread_mutex_unlock(&lock);
        sleep(rand() % 2);
    }
    return NULL;
}

void *consumer(void *param) {
    int consumed = 0;
    while (consumed < 50) {
        pthread_mutex_lock(&lock);
        while (count == 0) {
            pthread_cond_wait(&cond_empty, &lock);
        }

        // Consume an item
        int item = buffer[count - 1];
        printf("Consumer consumed: %d\n", item);
        count--;
        consumed++;

        pthread_cond_signal(&cond_full);
        pthread_mutex_unlock(&lock);
        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond_full, NULL);
    pthread_cond_init(&cond_empty, NULL);

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&producers[i], NULL, producer, NULL);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Join producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond_full);
    pthread_cond_destroy(&cond_empty);

    printf("All threads have finished their work.\n");
    return 0;
}