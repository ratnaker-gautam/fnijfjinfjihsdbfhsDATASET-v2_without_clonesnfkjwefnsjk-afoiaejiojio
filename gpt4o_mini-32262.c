//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ITEMS 10
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 3

int queue[MAX_ITEMS];
int count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t full = PTHREAD_COND_INITIALIZER;
pthread_cond_t empty = PTHREAD_COND_INITIALIZER;

void* producer(void* id) {
    int producer_id = *(int*)id;
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3);  // Simulate work
        
        // Produce an item (a simple integer in this case)
        int item = rand() % 100;

        pthread_mutex_lock(&mutex);
        
        while (count == MAX_ITEMS) {
            printf("Producer %d: Waiting, queue full!\n", producer_id);
            pthread_cond_wait(&full, &mutex);
        }
        
        queue[count++] = item;
        printf("Producer %d: Produced item %d, queue size %d\n", producer_id, item, count);
        
        pthread_cond_signal(&empty);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* consumer(void* id) {
    int consumer_id = *(int*)id;
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3);  // Simulate work

        pthread_mutex_lock(&mutex);
        
        while (count == 0) {
            printf("Consumer %d: Waiting, queue empty!\n", consumer_id);
            pthread_cond_wait(&empty, &mutex);
        }
        
        int item = queue[--count];
        printf("Consumer %d: Consumed item %d, queue size %d\n", consumer_id, item, count);
        
        pthread_cond_signal(&full);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS];
    int consumer_ids[NUM_CONSUMERS];

    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i + 1;  // Producer IDs are 1-indexed
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i + 1;  // Consumer IDs are 1-indexed
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);
    }

    // Join producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    printf("All producers and consumers have completed their tasks.\n");

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&full);
    pthread_cond_destroy(&empty);

    return 0;
}