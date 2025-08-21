//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_OF_SHARED_RESOURCES 3
#define NUM_OF_THREADS 5

// shared resources
char shared_resource1[50] = "Resource 1";
char shared_resource2[50] = "Resource 2";
char shared_resource3[50] = "Resource 3";

// mutexes and semaphores
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex3 = PTHREAD_MUTEX_INITIALIZER;
sem_t sem[NUM_OF_SHARED_RESOURCES];

// function prototypes
void *thread_function(void *param);
void init_semaphores();

int main() {
    pthread_t thread_id[NUM_OF_THREADS];
    int i;

    // initialize semaphores
    init_semaphores();

    // create threads
    for (i = 0; i < NUM_OF_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, thread_function, (void *)i);
    }

    // join threads
    for (i = 0; i < NUM_OF_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}

void *thread_function(void *param) {
    int thread_num = (int)param;
    int i;

    // wait for initialization to complete
    sem_wait(&sem[0]);

    // access shared resources
    for (i = 0; i < NUM_OF_SHARED_RESOURCES; i++) {
        pthread_mutex_lock(&mutex1);
        printf("Thread %d accessing shared resource %d\n", thread_num, i+1);
        pthread_mutex_unlock(&mutex1);

        sem_wait(&sem[i]);
        printf("Thread %d accessing shared resource %d\n", thread_num, i+1);
        sem_post(&sem[i]);
    }

    return NULL;
}

void init_semaphores() {
    int i;

    // initialize semaphores
    for (i = 0; i < NUM_OF_SHARED_RESOURCES; i++) {
        sem_init(&sem[i], 0, 1);
    }
}