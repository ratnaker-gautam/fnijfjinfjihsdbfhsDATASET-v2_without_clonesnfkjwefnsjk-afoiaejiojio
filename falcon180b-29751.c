//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define MAX_NUM 1000000

int count = 0;
int shared_count = 0;

sem_t mutex;
sem_t shared_mutex;

void *sum_thread(void *arg) {
    int i;
    int num = (int) arg;
    int shared_count_copy;

    sem_wait(&mutex);
    count++;
    sem_post(&mutex);

    for (i = num; i <= MAX_NUM; i++) {
        sem_wait(&shared_mutex);
        shared_count_copy = shared_count;
        shared_count++;
        sem_post(&shared_mutex);
        printf("Thread %d: %d\n", num, i);
        usleep(100000);
    }

    sem_wait(&mutex);
    count--;
    sem_post(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    int shared_count_copy;
    int start_num;

    srand(time(NULL));
    start_num = rand() % MAX_NUM + 1;

    sem_init(&mutex, 0, 1);
    sem_init(&shared_mutex, 0, 1);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *) start_num);
        start_num += MAX_NUM / NUM_THREADS;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&shared_mutex);

    return 0;
}