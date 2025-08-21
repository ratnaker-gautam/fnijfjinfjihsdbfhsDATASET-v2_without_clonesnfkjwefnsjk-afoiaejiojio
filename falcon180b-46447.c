//Falcon-180B DATASET v1.0 Category: Memory management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 10

char buffer[BUFFER_SIZE];
int read_pos = 0;
int write_pos = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg) {
    char *name = (char *) arg;
    int id = strlen(name);
    while (1) {
        pthread_mutex_lock(&mutex);
        if ((write_pos + id) % BUFFER_SIZE == read_pos) {
            printf("Buffer is full. Producer %s is waiting...\n", name);
            pthread_mutex_unlock(&mutex);
            sleep(1);
            continue;
        }
        buffer[write_pos] = name[0];
        write_pos = (write_pos + id + 1) % BUFFER_SIZE;
        printf("Producer %s produced %c\n", name, name[0]);
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
}

void *consumer(void *arg) {
    char *name = (char *) arg;
    int id = strlen(name);
    while (1) {
        pthread_mutex_lock(&mutex);
        if (read_pos == write_pos) {
            printf("Buffer is empty. Consumer %s is waiting...\n", name);
            pthread_mutex_unlock(&mutex);
            sleep(1);
            continue;
        }
        printf("Consumer %s consumed %c\n", name, buffer[read_pos]);
        read_pos = (read_pos + id + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    char *names[NUM_THREADS] = {"Alice", "Bob", "Charlie", "David"};
    int ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = strlen(names[i]);
        pthread_create(&threads[i], NULL, (i % 2 == 0)? producer : consumer, names[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}