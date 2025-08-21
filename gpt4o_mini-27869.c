//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define N_BAGGAGE_HANDLERS 3

sem_t sem_empty;
sem_t sem_full;
pthread_mutex_t mutex;
int baggage[MAX_BAGGAGE];
int in = 0, out = 0;

void* baggage_producer(void* arg) {
    int id = *((int*)arg);
    while (1) {
        int bag_id = rand() % 1000; // Generate a random baggage ID
        sem_wait(&sem_empty);
        pthread_mutex_lock(&mutex);

        baggage[in] = bag_id;
        printf("Handler %d produced baggage %d\n", id, bag_id);
        in = (in + 1) % MAX_BAGGAGE;

        pthread_mutex_unlock(&mutex);
        sem_post(&sem_full);
        
        sleep(rand() % 3 + 1); // Simulate time taken to process
    }
    return NULL;
}

void* baggage_consumer(void* arg) {
    int id = *((int*)arg);
    while (1) {
        sem_wait(&sem_full);
        pthread_mutex_lock(&mutex);

        int bag_id = baggage[out];
        printf("Processor %d is processing baggage %d\n", id, bag_id);
        out = (out + 1) % MAX_BAGGAGE;

        pthread_mutex_unlock(&mutex);
        sem_post(&sem_empty);
        
        // Simulate processing time
        sleep(rand() % 4 + 1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t producers[N_BAGGAGE_HANDLERS];
    pthread_t consumers[N_BAGGAGE_HANDLERS];
    int ids[N_BAGGAGE_HANDLERS];

    sem_init(&sem_empty, 0, MAX_BAGGAGE);
    sem_init(&sem_full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < N_BAGGAGE_HANDLERS; i++) {
        ids[i] = i + 1;
        pthread_create(&producers[i], NULL, baggage_producer, &ids[i]);
        pthread_create(&consumers[i], NULL, baggage_consumer, &ids[i]);
    }

    for (int i = 0; i < N_BAGGAGE_HANDLERS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    sem_destroy(&sem_empty);
    sem_destroy(&sem_full);
    pthread_mutex_destroy(&mutex);

    return 0;
}