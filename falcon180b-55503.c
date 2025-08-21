//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define MAX_BUFFER_SIZE 1000

typedef struct {
    char data[MAX_BUFFER_SIZE];
    int length;
    sem_t mutex;
    sem_t empty;
    sem_t full;
} buffer_t;

void init_buffer(buffer_t* buf) {
    buf->length = 0;
    sem_init(&buf->mutex, 0, 1);
    sem_init(&buf->empty, 0, NUM_THREADS);
    sem_init(&buf->full, 0, 0);
}

void* producer(void* arg) {
    char* data = (char*)arg;
    buffer_t* buf = (buffer_t*)data;

    while(1) {
        sem_wait(&buf->empty);
        sem_wait(&buf->mutex);

        if(buf->length == MAX_BUFFER_SIZE) {
            sem_post(&buf->mutex);
            continue;
        }

        strcat(buf->data, data);
        buf->length += strlen(data);

        sem_post(&buf->full);
        sem_post(&buf->mutex);

        usleep(100);
    }

    return NULL;
}

void* consumer(void* arg) {
    buffer_t* buf = (buffer_t*)arg;

    while(1) {
        sem_wait(&buf->full);
        sem_wait(&buf->mutex);

        if(buf->length == 0) {
            sem_post(&buf->mutex);
            continue;
        }

        printf("%s", buf->data);
        buf->length = 0;

        sem_post(&buf->empty);
        sem_post(&buf->mutex);

        usleep(100);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    buffer_t buf;
    int i;

    init_buffer(&buf);

    for(i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, producer, (void*)&buf);
    }

    for(i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, consumer, (void*)&buf);
    }

    for(i = 0; i < NUM_THREADS*2; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}