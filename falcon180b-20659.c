//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define NUM_RESOURCES 5
#define MAX_SLEEP_TIME 1000

int count = 0;
int available_resources = NUM_RESOURCES;

sem_t mutex;
sem_t resource_sem[NUM_RESOURCES];

void init_semaphores()
{
    int i;
    for(i = 0; i < NUM_RESOURCES; i++)
    {
        sem_init(&resource_sem[i], 0, 1);
    }
    sem_init(&mutex, 0, 1);
}

void acquire_resource(int resource_id)
{
    sem_wait(&mutex);
    sem_wait(&resource_sem[resource_id]);
    count++;
    available_resources--;
    printf("Thread %d acquired resource %d\n", count, resource_id);
    sleep(rand() % MAX_SLEEP_TIME);
    sem_post(&resource_sem[resource_id]);
    sem_post(&mutex);
}

void release_resource(int resource_id)
{
    sem_wait(&mutex);
    sem_post(&resource_sem[resource_id]);
    available_resources++;
    printf("Thread %d released resource %d\n", count, resource_id);
    sem_post(&mutex);
}

void* thread_function(void* arg)
{
    int thread_id = *((int*) arg);
    int i;

    for(i = 0; i < 5; i++)
    {
        acquire_resource(rand() % NUM_RESOURCES);
        printf("Thread %d acquired resource %d\n", thread_id, i);
        sleep(rand() % MAX_SLEEP_TIME);
        release_resource(i);
        printf("Thread %d released resource %d\n", thread_id, i);
    }

    pthread_exit(0);
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int i;

    srand(time(NULL));

    init_semaphores();

    for(i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, thread_function, (void*) &i);
    }

    for(i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}