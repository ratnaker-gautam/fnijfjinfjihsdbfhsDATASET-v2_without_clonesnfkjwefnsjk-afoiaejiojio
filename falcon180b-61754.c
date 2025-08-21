//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 100

int buffer[BUFFER_SIZE];
int in = 0, out = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg) {
    int i = 0;
    while (i < 10) {
        pthread_mutex_lock(&mutex);
        while (out == in && in % BUFFER_SIZE!= 0) {
            pthread_mutex_unlock(&mutex);
            usleep(100);
            pthread_mutex_lock(&mutex);
        }
        buffer[in % BUFFER_SIZE] = i;
        in++;
        pthread_mutex_unlock(&mutex);
        i++;
    }
    return NULL;
}

void *consumer(void *arg) {
    int i = 0;
    while (i < 10) {
        pthread_mutex_lock(&mutex);
        while (in == out && out % BUFFER_SIZE!= 0) {
            pthread_mutex_unlock(&mutex);
            usleep(100);
            pthread_mutex_lock(&mutex);
        }
        printf("%d ", buffer[out % BUFFER_SIZE]);
        out++;
        pthread_mutex_unlock(&mutex);
        i++;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        if (i < 2) {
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