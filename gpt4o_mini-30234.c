//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

pthread_mutex_t mutex;
sem_t sem_empty, sem_full;

char buffer[BUFFER_SIZE][256];
int in = 0, out = 0;

void paranoia_delay() {
    int delay = rand() % 3;
    sleep(delay);
}

void* producer(void* param) {
    char message[256];
    while (1) {
        paranoia_delay();
        
        snprintf(message, sizeof(message), "Message from producer %ld", (long)param);
        
        sem_wait(&sem_empty);
        pthread_mutex_lock(&mutex);
        
        if ((in + 1) % BUFFER_SIZE == out) {
            printf("Producer %ld waiting, buffer full!\n", (long)param);
        } else {
            strcpy(buffer[in], message);
            in = (in + 1) % BUFFER_SIZE;
            printf("Producer %ld produced: %s\n", (long)param, message);
        }
        
        pthread_mutex_unlock(&mutex);
        sem_post(&sem_full);
    }
    
    return NULL;
}

void* consumer(void* param) {
    char message[256];
    while (1) {
        paranoia_delay();
        
        sem_wait(&sem_full);
        pthread_mutex_lock(&mutex);
        
        if (in == out) {
            printf("Consumer %ld waiting, buffer empty!\n", (long)param);
        } else {
            strcpy(message, buffer[out]);
            out = (out + 1) % BUFFER_SIZE;
            printf("Consumer %ld consumed: %s\n", (long)param, message);
        }
        
        pthread_mutex_unlock(&mutex);
        sem_post(&sem_empty);
    }
    
    return NULL;
}

void initialize_resources() {
    pthread_mutex_init(&mutex, NULL);
    sem_init(&sem_empty, 0, BUFFER_SIZE);
    sem_init(&sem_full, 0, 0);
}

void cleanup_resources() {
    pthread_mutex_destroy(&mutex);
    sem_destroy(&sem_empty);
    sem_destroy(&sem_full);
}

int main() {
    pthread_t producers[NUM_THREADS], consumers[NUM_THREADS];

    initialize_resources();

    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_create(&producers[i], NULL, producer, (void*)i);
        pthread_create(&consumers[i], NULL, consumer, (void*)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    cleanup_resources();

    return 0;
}