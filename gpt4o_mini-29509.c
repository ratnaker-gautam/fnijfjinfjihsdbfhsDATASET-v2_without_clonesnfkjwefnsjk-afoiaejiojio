//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

typedef struct {
    int id;
    char message[256];
} thread_params_t;

typedef struct {
    char buffer[BUFFER_SIZE][256];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond_produce;
    pthread_cond_t cond_consume;
} shared_buffer_t;

shared_buffer_t shared_buffer;

void* producer(void* params) {
    thread_params_t* p = (thread_params_t*)params;

    for (int i = 0; i < 5; ++i) {
        snprintf(shared_buffer.buffer[shared_buffer.count], sizeof(shared_buffer.buffer[0]), "Producer %d: Message %d", p->id, i + 1);
        
        pthread_mutex_lock(&shared_buffer.mutex);
        
        while (shared_buffer.count == BUFFER_SIZE) {
            pthread_cond_wait(&shared_buffer.cond_produce, &shared_buffer.mutex);
        }
        
        shared_buffer.count++;
        printf("%s\n", shared_buffer.buffer[shared_buffer.count - 1]);
        
        pthread_cond_signal(&shared_buffer.cond_consume);
        pthread_mutex_unlock(&shared_buffer.mutex);
        
        sleep(rand() % 3); // simulate time taken to produce
    }

    return NULL;
}

void* consumer(void* params) {
    thread_params_t* p = (thread_params_t*)params;

    for (int i = 0; i < 5; ++i) {
        pthread_mutex_lock(&shared_buffer.mutex);
        
        while (shared_buffer.count == 0) {
            pthread_cond_wait(&shared_buffer.cond_consume, &shared_buffer.mutex);
        }
        
        shared_buffer.count--;
        printf("Consumer %d: Consumed '%s'\n", p->id, shared_buffer.buffer[shared_buffer.count]);
        
        pthread_cond_signal(&shared_buffer.cond_produce);
        pthread_mutex_unlock(&shared_buffer.mutex);
        
        sleep(rand() % 3); // simulate time taken to consume
    }

    return NULL;
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    thread_params_t params[NUM_THREADS];

    shared_buffer.count = 0;
    pthread_mutex_init(&shared_buffer.mutex, NULL);
    pthread_cond_init(&shared_buffer.cond_produce, NULL);
    pthread_cond_init(&shared_buffer.cond_consume, NULL);

    for (int i = 0; i < NUM_THREADS; ++i) {
        params[i].id = i;
        pthread_create(&producers[i], NULL, producer, (void*)&params[i]);
        pthread_create(&consumers[i], NULL, consumer, (void*)&params[i]);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    pthread_mutex_destroy(&shared_buffer.mutex);
    pthread_cond_destroy(&shared_buffer.cond_produce);
    pthread_cond_destroy(&shared_buffer.cond_consume);

    return 0;
}