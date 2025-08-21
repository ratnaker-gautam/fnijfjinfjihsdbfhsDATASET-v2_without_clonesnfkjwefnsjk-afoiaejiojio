//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 100

int data[MAX_DATA_SIZE];
int data_size = 0;
int data_index = 0;

pthread_mutex_t data_mutex = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg) {
    int id = *((int *) arg);
    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&data_mutex);
        data[data_index] = id * 10 + i;
        data_index++;
        if (data_index >= MAX_DATA_SIZE) {
            data_index = 0;
        }
        pthread_mutex_unlock(&data_mutex);
        sleep(1);
    }
    return NULL;
}

void *consumer(void *arg) {
    int id = *((int *) arg);
    while (1) {
        pthread_mutex_lock(&data_mutex);
        if (data_index == 0) {
            pthread_mutex_unlock(&data_mutex);
            sleep(1);
            continue;
        }
        int value = data[data_index - 1];
        printf("%d consumed %d\n", id, value);
        data_index--;
        pthread_mutex_unlock(&data_mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, producer, &ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}