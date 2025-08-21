//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define NUM_ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int itemCount = 0;

pthread_mutex_t mutex;
pthread_cond_t full, empty;

void* producer(void* id) {
    int producer_id = *((int*)id);
    for (int i = 0; i < NUM_ITEMS; i++) {
        sleep(rand() % 3); // Simulate variable production time

        pthread_mutex_lock(&mutex);
        while (itemCount == BUFFER_SIZE) {
            pthread_cond_wait(&full, &mutex);
        }
        buffer[in] = i;
        printf("Producer %d produced item %d\n", producer_id, i);
        in = (in + 1) % BUFFER_SIZE;
        itemCount++;
        pthread_cond_signal(&empty);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* consumer(void* id) {
    int consumer_id = *((int*)id);
    for (int i = 0; i < NUM_ITEMS; i++) {
        sleep(rand() % 3); // Simulate variable consumption time

        pthread_mutex_lock(&mutex);
        while (itemCount == 0) {
            pthread_cond_wait(&empty, &mutex);
        }
        int item = buffer[out];
        printf("Consumer %d consumed item %d\n", consumer_id, item);
        out = (out + 1) % BUFFER_SIZE;
        itemCount--;
        pthread_cond_signal(&full);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS];
    int consumer_ids[NUM_CONSUMERS];

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&full, NULL);
    pthread_cond_init(&empty, NULL);

    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);
    }

    // Wait for all producer threads to finish
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for all consumer threads to finish
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&full);
    pthread_cond_destroy(&empty);

    return 0;
}