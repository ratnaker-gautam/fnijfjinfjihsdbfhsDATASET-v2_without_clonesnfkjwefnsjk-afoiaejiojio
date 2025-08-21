//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX 10

int count = 0;

sem_t empty, full, mutex;

void init_semaphores() {
    sem_init(&empty, 0, MAX);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
}

void producer(void *arg) {
    int id = *(int *) arg;
    char name[20] = {0};
    sprintf(name, "Producer %d", id);
    printf("Producer %s started\n", name);

    for (int i = 0; i < 50; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        printf("Producer %s produced item %d\n", name, i);
        count++;

        if (count == MAX) {
            printf("Buffer is full. Producer %s is waiting...\n", name);
            fflush(stdout);
            sleep(1);
        } else {
            printf("Producer %s added item to buffer\n", name);
        }

        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }

    printf("Producer %s finished\n", name);
}

void consumer(void *arg) {
    int id = *(int *) arg;
    char name[20] = {0};
    sprintf(name, "Consumer %d", id);
    printf("Consumer %s started\n", name);

    for (int i = 0; i < 50; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        printf("Consumer %s consumed item %d\n", name, i);
        count--;

        if (count == 0) {
            printf("Buffer is empty. Consumer %s is waiting...\n", name);
            fflush(stdout);
            sleep(1);
        } else {
            printf("Consumer %s removed item from buffer\n", name);
        }

        sem_post(&mutex);
        sem_post(&empty);

        sleep(1);
    }

    printf("Consumer %s finished\n", name);
}

int main() {
    pthread_t thread_id[2];
    int ids[2] = {0, 1};

    init_semaphores();

    pthread_create(&thread_id[0], NULL, producer, &ids[0]);
    pthread_create(&thread_id[1], NULL, consumer, &ids[1]);

    pthread_join(thread_id[0], NULL);
    pthread_join(thread_id[1], NULL);

    return 0;
}