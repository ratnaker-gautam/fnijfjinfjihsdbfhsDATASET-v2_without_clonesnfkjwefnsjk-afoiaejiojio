//Falcon-180B DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 100

char buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg) {
    int i;
    for (i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);
        while (out_pos - in_pos == BUFFER_SIZE) {
            pthread_mutex_unlock(&mutex);
            usleep(100);
            pthread_mutex_lock(&mutex);
        }
        buffer[out_pos++] = 'A' + i;
        in_pos++;
        printf("Produced: %c\n", 'A' + i);
        pthread_mutex_unlock(&mutex);
        usleep(500);
    }
    return NULL;
}

void *consumer(void *arg) {
    int i;
    for (i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);
        while (out_pos - in_pos == 0) {
            pthread_mutex_unlock(&mutex);
            usleep(100);
            pthread_mutex_lock(&mutex);
        }
        printf("Consumed: %c\n", buffer[in_pos++]);
        out_pos++;
        pthread_mutex_unlock(&mutex);
        usleep(500);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, producer, NULL);
        } else {
            pthread_create(&threads[i], NULL, consumer, NULL);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}