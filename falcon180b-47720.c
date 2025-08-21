//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_NUM 100
#define NUM_THREADS 5
#define WAIT_TIME 100

int num = 0;
int total = 0;

sem_t num_sem;
sem_t total_sem;

void *arithmetic(void *arg) {
    int id = *(int *)arg;
    printf("Thread %d started\n", id);

    while (1) {
        sem_wait(&num_sem);
        sem_wait(&total_sem);

        int current_num = num;
        printf("Thread %d got number %d\n", id, current_num);

        int result = current_num * current_num;
        total += result;

        printf("Thread %d calculated %d^2 = %d\n", id, current_num, result);

        sem_post(&total_sem);
        sem_post(&num_sem);

        sleep(WAIT_TIME);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));
    num = rand() % MAX_NUM;

    printf("Initial number: %d\n", num);

    sem_init(&num_sem, 0, 1);
    sem_init(&total_sem, 0, 0);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, arithmetic, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total: %d\n", total);

    sem_destroy(&num_sem);
    sem_destroy(&total_sem);

    return 0;
}